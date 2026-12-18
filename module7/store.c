#include "calendar.h"
#include <stdio.h>

// Report SQL errors and release SQLite's allocated error message.
static int run(Calendar *cal, const char *sql) {
    char *error = NULL;
    if (!sql || sqlite3_exec(cal->db, sql, NULL, NULL, &error)) {
        fprintf(stderr, "Calendar error: %s\n", error ? error : "out of memory");
        sqlite3_free(error);
        return 0;
    }
    return 1;
}

int setup(Calendar *cal) {
    sqlite3_busy_timeout(cal->db, 3000);
    return run(cal, "CREATE TABLE IF NOT EXISTS events("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, title TEXT NOT NULL,"
                    "day TEXT NOT NULL, start TEXT NOT NULL, finish TEXT NOT NULL)");
}

static int count_row(void *data, int n, char **values, char **names) {
    (void)n; (void)values; (void)names;
    ++*(int *)data;
    return 0;
}
// %Q quotes user text including apostrophes. A write transaction protects
// the overlap check and the change from other calendar processes.
void save(Calendar *cal, int id, const Event *e) {
    if (!run(cal, "BEGIN IMMEDIATE")) return;
    char *check = sqlite3_mprintf(
        "SELECT id FROM events WHERE day=%Q AND start<%Q AND finish>%Q AND id<>%d",
        e->day, e->end, e->start, id);
    int count = 0;
    char *error = NULL;
    if (!check || sqlite3_exec(cal->db, check, count_row, &count, &error) || count) {
        puts(count ? "Conflict! That time is already booked." : "Lookup failed.");
        sqlite3_free(error);
        sqlite3_free(check);
        run(cal, "ROLLBACK");
        return;
    }
    sqlite3_free(check);
    char *sql = id ?
        sqlite3_mprintf("UPDATE events SET title=%Q,day=%Q,start=%Q,finish=%Q WHERE id=%d",
                        e->title,e->day,e->start,e->end,id) :
        sqlite3_mprintf("INSERT INTO events(title,day,start,finish) VALUES(%Q,%Q,%Q,%Q)",
                        e->title,e->day,e->start,e->end);
    if (run(cal, sql) && run(cal, "COMMIT"))
        puts(sqlite3_changes(cal->db) ? "Event saved." : "ID not found.");
    else run(cal, "ROLLBACK");
    sqlite3_free(sql);
}

void remove_event(Calendar *cal, int id) {
    char *sql = sqlite3_mprintf("DELETE FROM events WHERE id=%d", id);
    if (run(cal, sql))
        puts(sqlite3_changes(cal->db) ? "Event deleted." : "ID not found.");
    sqlite3_free(sql);
}

// SQLite calls this once for each matching record.
static int print_event(void *data, int n, char **v, char **names) {
    (void)n; (void)names;
    ++*(int *)data;
    printf("#%s  %s  %s-%s  %s\n", v[0], v[1], v[2], v[3], v[4]);
    return 0;
}

void show(Calendar *cal, const char *day, int upcoming) {
    int rows = 0;
    char *filter = day ? sqlite3_mprintf("WHERE day=%Q",day) :
        sqlite3_mprintf("%s", upcoming ?
        "WHERE day||' '||finish > strftime('%Y-%m-%d %H:%M','now','localtime')" : "");
    char *sql = filter ? sqlite3_mprintf(
        "SELECT id,day,start,finish,title FROM events %s ORDER BY day,start",filter) : NULL;
    if (!sql || sqlite3_exec(cal->db,sql,print_event,&rows,NULL))
        puts("Could not read calendar.");
    else if (!rows) puts("No matching events.");
    sqlite3_free(filter);
    sqlite3_free(sql);
}
