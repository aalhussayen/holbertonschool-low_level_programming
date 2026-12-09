#include <stdio.h>
#include <math.h>

/**
 * main - Prints the largest prime factor of 612852475143
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
	double n = 612852475143.0;
	double factor = 2.0;
	double largest = 0.0;

	while (n > 1.0)
	{
		if (fmod(n, factor) == 0.0)
		{
			largest = factor;
			n = n / factor;
		}
		else
			factor++;
	}
	printf("%.0f\n", largest);
	return (0);
}
