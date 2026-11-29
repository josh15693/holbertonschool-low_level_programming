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
char *s;

va_start(ap, n);

while (i < n)
{
	s = va_arg(ap, char *);
	if (s == NULL)
		printf("(nil)");
	else
		printf("%s", s);

	i++;
	if (i < n && separator != NULL)
	{
		printf("%s", separator);
	}
}
	va_end(ap);
	printf("\n");
}
