#include "main.h"
#include <stdlib.h>

/**
 * array_range - creates an array of integers from min to max (both included)
 * @min: first value
 * @max: last value
 *
 * Return: pointer to the new array, or NULL if min > max or malloc fails
 */
int *array_range(int min, int max)
{
	int *arr;
	unsigned int size, i;

	if (min > max)
		return (NULL);

	size = (unsigned int)max - (unsigned int)min + 1;
	arr = malloc(sizeof(int) * size);
	if (arr == NULL)
		return (NULL);

	for (i = 0; i < size; i++)
		arr[i] = min + i;

	return (arr);
}
