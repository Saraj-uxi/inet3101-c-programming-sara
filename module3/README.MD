# Module 3 - Colossus Airlines

## Problem Statement

For this assignment, I had to create a seating reservation program for Colossus Airlines. The airline has one plane with 128 seats and makes four flights every day. The program allows users to check available seats, assign passengers, delete reservations and view passengers in alphabetical order.

## Describe the Solution

I used a structure to store the seat number, passenger's first and last name, and whether the seat was assigned. I also used a two-dimensional array to keep track of the seats for each flight separately.

I divided the program into different functions so each function would handle a specific task. For example, one function counts empty seats while another handles reservations.

I used three levels of menus to allow users to choose their flight and manage reservations. I also included a confirmation option so users can cancel a reservation change before making it.

The outbound flight numbers are 101 and 103. The inbound flight numbers are 102 and 104.

## Pros and Cons of My Solution

### Pros

- The menus are easy to follow.
- Each flight has its own seating information.
- The program prevents double booking.
- Users can cancel an assignment or deletion.
- Separate functions make the code easier to understand.

### Cons

- Reservations are lost when the program closes.
- The number of flights and seats are fixed.
- The program only accepts single-word first and last names.
- The alphabetical sorting method can be slower with larger lists.

## Screenshots

### Flight Selection and Empty Seat Count
![Flight Selection](flight.png)

### Seat Assignment
![Seat Assignment](assignment.png)

### Alphabetical Passenger List
![Passenger List](alphabetical.png)

### Available Seats
![Empty Seats](empty.png)

### Seat Deletion
![Deletion](deletion.png)

### Cancellation
![Cancellation](cancel.png)
