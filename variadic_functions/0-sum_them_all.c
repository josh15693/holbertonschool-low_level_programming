#include <stdarg.h>
#include <stddef.h>
/**
 * sum_them_all - returns sum of all its parameters
 * @n: number of integers to be passed to function
 * Return: total of parameters
 */
int sum_them_all(const unsigned int n, ...)
{
if (n == NULL)
return (0);

va_list ap;
int total = 0;
unsigned int i = 0;

va_start(ap, n);
while (i < n)
{
	total = total + va_arg(ap, int);
	i++;
}
va_end(ap);
return (total);
}
