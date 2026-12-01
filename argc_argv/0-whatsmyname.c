#include <stdio.h>
/**
 * main - prints the name of the program, followed by a new line
 * @argv: array of command-line argument strings
 * @argc: count of command-line arguments
 * Description: argv[0] holds the program name exactly as it was
 * invoked
 *
 * Return: Always 0 (Success)
 */

int main(int argc, char *argv[])
{
(void)argc;
printf("%s\n", argv[0]);
return (0);
}

