#include "variadic_functions.h"
#include <stdarg.h>
#include <stdio.h>

/**
 * print_arg - prints the next argument according to its format character
 * @c: the format character
 * @sep: separator to print before the argument
 * @args: list of arguments
 *
 * Return: 1 if something was printed, otherwise 0
 */
static int print_arg(char c, char *sep, va_list *args)
{
	char *str;

	switch (c)
	{
	case 'c':
		printf("%s%c", sep, va_arg(*args, int));
		return (1);
	case 'i':
		printf("%s%d", sep, va_arg(*args, int));
		return (1);
	case 'f':
		printf("%s%f", sep, va_arg(*args, double));
		return (1);
	case 's':
		str = va_arg(*args, char *);
		if (str == NULL)
			str = "(nil)";
		printf("%s%s", sep, str);
		return (1);
	}

	return (0);
}

/**
 * print_all - prints anything
 * @format: list of the types of the arguments passed to the function
 */
void print_all(const char * const format, ...)
{
	va_list args;
	int i;
	char *sep;

	va_start(args, format);
	i = 0;
	sep = "";

	while (format != NULL && format[i] != '\0')
	{
		if (print_arg(format[i], sep, &args))
			sep = ", ";
		i++;
	}

	printf("\n");
	va_end(args);
}
