#include "main.h"

/**
 * _atoi - Converts a string to an integer
 * @s: The string to convert
 *
 * Description: Every '-' before the number flips the sign. The number is
 * built from negative values so the smallest int never overflows.
 *
 * Return: The converted number, or 0 if the string has no digits
 */
int _atoi(char *s)
{
	int i, sign, result;

	i = 0;
	sign = 1;
	result = 0;
	while (s[i] != '\0' && (s[i] < '0' || s[i] > '9'))
	{
		if (s[i] == '-')
			sign = -sign;
		i++;
	}
	while (s[i] >= '0' && s[i] <= '9')
	{
		result = result * 10 - (s[i] - '0');
		i++;
	}
	if (sign == 1)
		result = -result;
	return (result);
}
