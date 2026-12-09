#include "main.h"

/**
 * print_digits - Prints a non-positive number, digit by digit
 * @n: The number to print, always zero or negative
 *
 * Return: Nothing
 */
static void print_digits(int n)
{
	if (n / 10 != 0)
		print_digits(n / 10);
	_putchar('0' - n % 10);
}

/**
 * print_number - Prints an integer
 * @n: The integer to print
 *
 * Return: Nothing
 */
void print_number(int n)
{
	if (n < 0)
		_putchar('-');
	else
		n = -n;
	print_digits(n);
}
