#include "main.h"

/**
 * _strcmp - Compares two strings, like strcmp
 * @s1: The first string
 * @s2: The second string
 *
 * Return: A value less than, equal to, or greater than 0, matching the
 * difference between the first differing characters
 */
int _strcmp(char *s1, char *s2)
{
	while (*s1 == *s2)
	{
		if (*s1 == '\0')
			return (0);
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}
