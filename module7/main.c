#define _XOPEN_SOURCE 700
#include "calendar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Read a whole line so that spaces in event titles are preserved.
static int ask(const char *prompt, char *out, size_t size) {
    char line[256];
    printf("%s",prompt);
    fflush(stdout);
    if (!fgets(line,sizeof line,stdin)) return 0;
    if (!strchr(line,'\n')) {
        int c;
        while ((c=getchar())!='\n' && c!=EOF) {}
        return 0;
    }
    line[strcspn(line,"\r\n")] = 0;
    if (strlen(line)>=size || !line[strspn(line," \t")]) return 0;
    strcpy(out,line);
    return 1;
}

// Round-trip through the local calendar to reject impossible dates.
static int get_day(char *day) {
    struct tm t = {.tm_hour=12, .tm_isdst=-1};
    char normalized[11];
    if (!ask("Date (YYYY-MM-DD): ",day,11)) return 0;
    char *end = strptime(day,"%Y-%m-%d",&t);
    return end && !*end && mktime(&t)!=(time_t)-1 &&
        strftime(normalized,sizeof normalized,"%Y-%m-%d",&t) && !strcmp(day,normalized);
}

static int get_time(const char *prompt, char *value) {
    return ask(prompt,value,6) && strlen(value)==5 && value[2]==':' &&
        strspn(value,"0123456789")==2 && strspn(value+3,"0123456789")==2 &&
        atoi(value)<24 && atoi(value+3)<60;
}

static int get_id(void) {
    char input[10];
    if (!ask("Event ID: ",input,sizeof input) ||
        strspn(input,"0123456789")!=strlen(input)) return 0;
    return atoi(input);
}

int main(int argc, char **argv) {
    Calendar cal = {0};
    if (argc>2) {
        fprintf(stderr,"Usage: ./calendar [database.db]\n");
        return 1;
    }
    if (sqlite3_open(argc==2 ? argv[1] : "calendar.db",&cal.db) || !setup(&cal)) {
        fprintf(stderr,"Cannot open calendar database.\n");
        sqlite3_close(cal.db);
        return 1;
    }
    char choice[2];
    while (!feof(stdin)) {
        puts("\n1 Add   2 List   3 Edit   4 Delete   5 By date   6 Upcoming   0 Exit");
        if (!ask("Choice: ",choice,sizeof choice)) continue;
        if (*choice=='0') break;
        Event e;
        int id=0;
        if (*choice=='3' || *choice=='4') {
            id=get_id();
            if (!id) { puts("Invalid ID."); continue; }
        }
        switch (*choice) {
            case '1':
            case '3':
                if (ask("Title: ",e.title,sizeof e.title) && get_day(e.day) &&
                    get_time("Start (HH:MM): ",e.start) &&
                    get_time("End (HH:MM): ",e.end) && strcmp(e.start,e.end)<0)
                    save(&cal,id,&e);
                else puts("Invalid input. Check date and time order.");
                break;
            case '2': show(&cal,NULL,0); break;
            case '4': remove_event(&cal,id); break;
            case '5':
                if (get_day(e.day)) show(&cal,e.day,0);
                else puts("Invalid date.");
                break;
            case '6': show(&cal,NULL,1); break;
            default: puts("Select 0 through 6.");
        }
    }
    sqlite3_close(cal.db);
    return 0;
}
