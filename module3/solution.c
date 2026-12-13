#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEATS 128
#define FLIGHTS 4

struct Seat {
    int seatNumber;
    int assigned;
    char firstName[40];
    char lastName[40];
};

struct Seat airplane[FLIGHTS][SEATS];

int flightNumbers[FLIGHTS] = {101, 103, 102, 104};

void initializeSeats(void)
{
    for (int i = 0; i < FLIGHTS; i++) {
        for (int j = 0; j < SEATS; j++) {
            airplane[i][j].seatNumber = j + 1;
            airplane[i][j].assigned = 0;
        }
    }
}

void showEmptyCount(int flight)
{
    int count = 0;

    for (int i = 0; i < SEATS; i++) {
        if (airplane[flight][i].assigned == 0)
            count++;
    }

    printf("Number of empty seats: %d\n", count);
}

void showEmptySeats(int flight)
{
    int count = 0;

    printf("Available seats:\n");

    for (int i = 0; i < SEATS; i++) {
        if (airplane[flight][i].assigned == 0) {
            printf("%4d", airplane[flight][i].seatNumber);
            count++;

            if (count % 10 == 0)
                printf("\n");
        }
    }

    if (count == 0)
        printf("No empty seats.");

    printf("\n");
}

void alphabeticalList(int flight)
{
    struct Seat temp[SEATS];
    int count = 0;

    for (int i = 0; i < SEATS; i++) {
        if (airplane[flight][i].assigned)
            temp[count++] = airplane[flight][i];
    }

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {

            int compare = strcmp(temp[i].lastName,
                                 temp[j].lastName);

            if (compare > 0 ||
                (compare == 0 &&
                 strcmp(temp[i].firstName,
                        temp[j].firstName) > 0)) {

                struct Seat swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    printf("Alphabetical passenger list:\n");

    if (count == 0)
        printf("No assigned seats.\n");

    for (int i = 0; i < count; i++) {
        printf("Seat %d: %s, %s\n",
               temp[i].seatNumber,
               temp[i].lastName,
               temp[i].firstName);
    }
}

void assignSeat(int flight)
{
    int number;
    char first[40], last[40];
    char confirm;

    printf("Enter seat number (1-128) or 0 to cancel: ");

    if (scanf("%d", &number) != 1) {
        scanf("%*s");
        printf("Invalid input.\n");
        return;
    }

    if (number == 0) {
        printf("Assignment cancelled.\n");
        return;
    }

    if (number < 1 || number > SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    int index = number - 1;

    if (airplane[flight][index].assigned) {
        printf("Seat already assigned.\n");
        return;
    }

    printf("Enter first name: ");
    if (scanf("%39s", first) != 1) return;

    printf("Enter last name: ");
    if (scanf("%39s", last) != 1) return;

    printf("Confirm assignment (y/n): ");
    if (scanf(" %c", &confirm) != 1) return;

    if (confirm != 'y' && confirm != 'Y') {
        printf("Assignment cancelled.\n");
        return;
    }

    strcpy(airplane[flight][index].firstName, first);
    strcpy(airplane[flight][index].lastName, last);

    airplane[flight][index].assigned = 1;

    printf("Seat %d successfully assigned to %s %s.\n",
           number, first, last);
}

void deleteSeat(int flight)
{
    int number;
    char confirm;

    printf("Enter seat number or 0 to cancel: ");

    if (scanf("%d", &number) != 1) {
        scanf("%*s");
        printf("Invalid input.\n");
        return;
    }

    if (number == 0) {
        printf("Deletion cancelled.\n");
        return;
    }

    if (number < 1 || number > SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    int index = number - 1;

    if (!airplane[flight][index].assigned) {
        printf("Seat is already empty.\n");
        return;
    }

    printf("Passenger: %s %s\n",
           airplane[flight][index].firstName,
           airplane[flight][index].lastName);

    printf("Confirm deletion (y/n): ");
    if (scanf(" %c", &confirm) != 1) return;

    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    airplane[flight][index].assigned = 0;
    airplane[flight][index].firstName[0] = '\0';
    airplane[flight][index].lastName[0] = '\0';

    printf("Seat assignment successfully deleted.\n");
}

void seatMenu(int flight)
{
    char choice;

    do {
        printf("\n--- Flight %d ---\n",
               flightNumbers[flight]);

        printf("a. Show number of empty seats\n");
        printf("b. Show list of empty seats\n");
        printf("c. Show alphabetical list of seats\n");
        printf("d. Assign a customer to a seat\n");
        printf("e. Delete a seat assignment\n");
        printf("f. Return to main menu\n");
        printf("Enter choice: ");

        if (scanf(" %c", &choice) != 1) return;

        switch (choice) {
            case 'a':
                showEmptyCount(flight);
                break;
            case 'b':
                showEmptySeats(flight);
                break;
            case 'c':
                alphabeticalList(flight);
                break;
            case 'd':
                assignSeat(flight);
                break;
            case 'e':
                deleteSeat(flight);
                break;
            case 'f':
                return;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 'f');
}

void flightMenu(int direction)
{
    char choice;
    int number;

    while (1) {
        printf("\n--- Flight Selection ---\n");

        if (direction == 0)
            printf("Outbound flights: 101, 103\n");
        else
            printf("Inbound flights: 102, 104\n");

        printf("a. Flight number\n");
        printf("b. Back to main menu\n");
        printf("Enter choice: ");

        if (scanf(" %c", &choice) != 1) return;

        if (choice == 'b')
            return;

        if (choice == 'a') {
            printf("Enter flight number: ");

            if (scanf("%d", &number) != 1) {
                scanf("%*s");
                printf("Invalid flight number.\n");
                continue;
            }

            int start = direction == 0 ? 0 : 2;

            for (int i = start; i < start + 2; i++) {
                if (flightNumbers[i] == number) {
                    seatMenu(i);
                    return;
                }
            }

            printf("Invalid flight number.\n");

        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main(void)
{
    char choice;

    initializeSeats();

    do {
        printf("\n===== Colossus Airlines =====\n");
        printf("a. Outbound Flight\n");
        printf("b. Inbound Flight\n");
        printf("c. Quit\n");
        printf("Enter choice: ");

        if (scanf(" %c", &choice) != 1)
            break;

        switch (choice) {
            case 'a':
                flightMenu(0);
                break;
            case 'b':
                flightMenu(1);
                break;
            case 'c':
                printf("Thank you for using Colossus Airlines!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 'c');

    return 0;
}
