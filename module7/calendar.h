#ifndef CALENDAR_H
#define CALENDAR_H
#include <sqlite3.h>
typedef struct {
    char title[81], day[11], start[6], end[6];
} Event;

typedef struct {
    sqlite3 *db;
} Calendar;

int setup(Calendar *cal);
void save(Calendar *cal, int id, const Event *event);
void remove_event(Calendar *cal, int id);
void show(Calendar *cal, const char *day, int upcoming);
#endif
