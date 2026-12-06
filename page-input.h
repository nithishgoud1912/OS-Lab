#ifndef PAGE_INPUT_H
#define PAGE_INPUT_H

#include <ctype.h>
#include <limits.h>
#include <stdio.h>

/* Keep the lab programs' stack arrays and simulation sizes bounded. */
enum { MAX_FRAMES = 1000, MAX_REFERENCES = 10000 };

static int read_page_number(int minimum, int maximum, int *value, const char *label)
{
    int c;
    do {
        c = getchar();
    } while (c != EOF && isspace(c));

    if (c == '+')
        c = getchar();

    int valid = c >= '0' && c <= '9';
    int number = 0;
    while (c != EOF && !isspace(c)) {
        if (c < '0' || c > '9') {
            valid = 0;
        } else if (valid) {
            int digit = c - '0';
            if (number > INT_MAX / 10 ||
                (number == INT_MAX / 10 && digit > INT_MAX % 10))
                valid = 0;
            else
                number = number * 10 + digit;
        }
        c = getchar();
    }

    if (!valid || number < minimum || number > maximum) {
        fprintf(stderr, "Invalid %s: enter an integer from %d to %d.\n", label, minimum, maximum);
        return 0;
    }
    *value = number;
    return 1;
}

#endif
