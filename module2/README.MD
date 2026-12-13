# Module 2 - Base-N Converter

## Problem Statement

The goal of this assignment is to create a C program that converts a decimal number into any base between 2 and 16. The program also needs to use special symbols instead of letters for values 10 through 15 and display an error when the user enters an invalid base.

## Describe the Solution

I created a function called to_base_n() that takes a decimal number and a target base. The program uses division and remainders to convert the number. I used recursion to print the digits in the correct order and an array to match each remainder with its correct character.

I also added a 0 prefix for octal and a 0x prefix for hexadecimal.

For example, converting 30 to base 8 gives 036, and converting 30 to base 16 gives 0x1%.

## Pros and Cons of Your Solution

### Pros
- Converts numbers into multiple bases.
- Checks for invalid bases.
- Uses the required custom symbols.
- Supports negative numbers.

### Cons
- Recursion uses additional stack memory.
- The program only converts one number per run.
- The input is limited to the range of a C int.
