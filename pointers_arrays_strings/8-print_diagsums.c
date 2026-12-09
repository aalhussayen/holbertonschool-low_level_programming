#include "main.h"
#include <stdio.h>

/**
 * print_diagsums - Prints the sum of the two diagonals of a square matrix
 * @a: The matrix, flattened into a single array
 * @size: The number of rows (and columns) of the matrix
 *
 * Return: Nothing
 */
void print_diagsums(int *a, int size)
{
	int i, main_sum, anti_sum;

	main_sum = 0;
	anti_sum = 0;
	for (i = 0; i < size; i++)
	{
		main_sum += a[i * size + i];
		anti_sum += a[i * size + (size - 1 - i)];
	}
	printf("%d, %d\n", main_sum, anti_sum);
}
