#include <stdarg.h>
#include <stdio.h>
/**
 * print_numbers - prints numbers separated by a given string
 * @separator: string to print between numbers; if NULL, no separator
 * @n: number of integers passed to the function
 *
 * Return: nothing
 */
void print_numbers(const char *separator, const unsigned int n, ...)
{
va_list ap;

unsigned int i = 0;

if (separator == NULL)
	separator = "";

va_start(ap, n);
while (i < n)
{
	printf("%d", va_arg(ap, int));
	i++;
	if (i < n)
	{
	printf("%s", separator);
	}
}
va_end(ap);
printf("\n");
}
