# Calendar Management System | INET 3101

## Problem Statement

When I have classes, work and appointments on the same day, it is easy to book two things at the same time. This terminal application lets me save events, review my schedule, update plans and delete canceled events. It checks for conflicts before saving.

## Design and Architecture Details

- main.c runs the menu, reads input and checks dates and times. An Event holds a title, date, start time and end time.
- calendar.h defines the Event and Calendar structures and the functions that operate on a Calendar pointer.
- store.c handles database access. SQLite stores each event in the events table with a unique numeric ID. The program quotes text with SQLite's %Q format. A write transaction keeps conflict checking and saving together.
- Two events on the same day overlap if the existing start is before the proposed end and the existing end is after the proposed start. Editing skips the current ID. Back-to-back events are allowed.

### Build and run on Ubuntu or WSL

Open a terminal in module7 and run

```sh
sudo apt update
sudo apt install -y build-essential libsqlite3-dev
make
make test
./calendar
```

The default file is calendar.db in the current directory. Run `./calendar school.db` to use a separate schedule. Tests use a temporary database. Running `make clean` removes only the executable.

| Option | Action |
| --- | --- |
| 1 | Add a title (up to 80 bytes), date (YYYY-MM-DD), start and end (24-hour HH:MM) |
| 2 | List events in chronological order and find their IDs |
| 3 | Enter an ID and reenter all four fields to edit |
| 4 | Delete immediately by ID |
| 5 | Show one date |
| 6 | Show ongoing and future events using local time |
| 0 | Close the database and exit |

## Pros and Cons of Your Solution

The database keeps records between runs. IDs let me edit one event even when two have the same title. The conflict check helps prevent double bookings, although it also blocks intentional overlaps. Events must end on the same day. The program has no recurring events, background reminders or network sharing. I would add weekly repeats for classes and a confirmation before deleting.

## Demo video link

https://drive.google.com/file/d/1sCtGkNlLIoDWNnx6GDCPWGFvG6I6yJKf/view?usp=sharing
