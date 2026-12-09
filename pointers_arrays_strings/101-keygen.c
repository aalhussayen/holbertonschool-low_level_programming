#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TARGET 2772
#define MIN_LEN 10
#define MAX_LEN 60
#define MIN_CHAR 33
#define MAX_CHAR 126

/**
 * main - Generates a random valid password for 101-crackme
 *
 * Description: 101-crackme accepts argv[1] when the sum of its byte
 * values (as signed char) equals 2772. This program picks a random
 * length, fills it with random printable characters, then adjusts the
 * last character so the total sum matches, retrying until the last
 * character also falls in the printable range.
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
    int length, i, sum, last, found;
    char password[MAX_LEN + 1];

    srand(time(NULL));
    found = 0;
    while (found == 0)
    {
        length = MIN_LEN + rand() % (MAX_LEN - MIN_LEN + 1);
        sum = 0;
        for (i = 0; i < length - 1; i++)
        {
            password[i] = MIN_CHAR + rand() % (MAX_CHAR - MIN_CHAR + 1);
            sum += password[i];
        }
        last = TARGET - sum;
        if (last >= MIN_CHAR && last <= MAX_CHAR)
        {
            password[length - 1] = last;
            password[length] = '\0';
            found = 1;
        }
    }
    printf("%s", password);
    return (0);
}
