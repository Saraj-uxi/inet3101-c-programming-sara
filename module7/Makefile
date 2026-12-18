CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
LDLIBS = -lsqlite3

calendar: main.c store.c calendar.h
	$(CC) $(CPPFLAGS) $(CFLAGS) main.c store.c -o calendar $(LDLIBS)

.PHONY: clean test
clean:
	rm -f calendar
test: calendar
	sh test.sh
