#include <stdio.h>
#include <stdarg.h>
/**
 * print_all - prints anything based on the format specifier
 * @format: string containing the types of arguments to print
 *
 * Description: Supports c (char), i (integer), f (float)
 * and s (string). Ignores unsupported format characters.
 *
 * Return: void
 */
void print_all(const char * const format, ...)
{
	va_list args;
	int i = 0;
	char *sep = "";
	char *str;

	if (format == NULL)
	{
		printf("\n");
		return;
	}
	va_start(args, format);
	while (format[i] != '\0')
	{
	switch (format[i])
	{
		case 'c':
			printf("%s%c", sep,  va_arg(args, int));
			sep = ", ";
			break;
		case 'i':
			printf("%s%d", sep,  va_arg(args, int));
			sep = ", ";
			break;
		case 'f':
			printf("%s%f", sep, va_arg(args, double));
			sep = ", ";
			break;
		case 's':
			str = va_arg(args, char *);
			if (str == NULL)
				str = "(nil)";
			printf("%s", sep);
			printf("%s", str);
			sep = ", ";
			break;
	}
	i++;
	}
	va_end(args);
	printf("\n");
}

