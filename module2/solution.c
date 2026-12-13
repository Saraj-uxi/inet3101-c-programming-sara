#include <stdio.h>

static void print_digits(unsigned int n, unsigned int base)
{
    const char digits[] = "0123456789!@#$%^";

    if (n >= base)
        print_digits(n / base, base);

    putchar(digits[n % base]);
}

void to_base_n(int number, int base)
{
    if (base < 2 || base > 16) {
        puts("Error: base must be between 2 and 16.");
        return;
    }

    unsigned int magnitude = number;

    if (number < 0) {
        putchar('-');
        magnitude = 0u - magnitude;
    }

    if (base == 8)
        putchar('0');
    else if (base == 16)
        printf("0x");

    print_digits(magnitude, base);
    putchar('\n');
}

int main(void)
{
    int number, base;

    printf("Decimal integer: ");
    if (scanf("%d", &number) != 1) {
        puts("Invalid integer.");
        return 1;
    }

    printf("Target base (2-16): ");
    if (scanf("%d", &base) != 1) {
        puts("Invalid base.");
        return 1;
    }

    to_base_n(number, base);
    return 0;
}
