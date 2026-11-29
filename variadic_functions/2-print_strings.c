#include <stdarg.h>
#include <stdio.h>
/**
 * print_strings - prints strings separated by a separator
 * @separator: string printed between strings, NULL means nothing
 * @n: number of strings to print
 *
 * Return: void
 */
void print_strings(const char *separator, const unsigned int n, ...)
{
va_list ap;
unsigned int i = 0;

va_start(ap, n);

while (i < n)
{
	printf("%s", va_arg(ap, char *));
	i++;
	if (i < n)
	{
		printf("%s", separator);
	}
}
	va_end(ap);
	printf("\n");
}
