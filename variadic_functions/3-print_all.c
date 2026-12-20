#include "variadic_functions.h"
#include <stdarg.h>
#include <stdio.h>

/**
 * struct type - a format character and its print function
 * @c: the format character
 * @f: function that prints the matching argument
 */
typedef struct type
{
	char c;
	void (*f)(char *sep, va_list *args);
} type_t;

/**
 * print_char - prints a char
 * @sep: separator to print before it
 * @args: list of arguments
 */
void print_char(char *sep, va_list *args)
{
	printf("%s%c", sep, va_arg(*args, int));
}

/**
 * print_int - prints an integer
 * @sep: separator to print before it
 * @args: list of arguments
 */
void print_int(char *sep, va_list *args)
{
	printf("%s%d", sep, va_arg(*args, int));
}

/**
 * print_float - prints a float
 * @sep: separator to print before it
 * @args: list of arguments
 */
void print_float(char *sep, va_list *args)
{
	printf("%s%f", sep, va_arg(*args, double));
}

/**
 * print_string - prints a string
 * @sep: separator to print before it
 * @args: list of arguments
 */
void print_string(char *sep, va_list *args)
{
	char *str;

	str = va_arg(*args, char *);
	if (str == NULL)
		str = "(nil)";
	printf("%s%s", sep, str);
}

/**
 * print_all - prints anything
 * @format: list of the types of the arguments passed to the function
 */
void print_all(const char * const format, ...)
{
	type_t types[] = {
		{'c', print_char},
		{'i', print_int},
		{'f', print_float},
		{'s', print_string},
		{'\0', NULL}
	};
	va_list args;
	int i, j;
	char *sep;

	va_start(args, format);
	i = 0;
	sep = "";

	while (format != NULL && format[i] != '\0')
	{
		j = 0;
		while (types[j].f != NULL && types[j].c != format[i])
			j++;
		if (types[j].f != NULL)
		{
			types[j].f(sep, &args);
			sep = ", ";
		}
		i++;
	}

	printf("\n");
	va_end(args);
}
