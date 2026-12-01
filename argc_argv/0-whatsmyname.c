#include <stdio.h>
/**
 * main - prints the name of the program, followed by a new line
 * @argc: number of command-line arguments
 * @argv: array of command-line argument strings
 *
 * Description: argv[0] holds the program name exactly as it was
 * invoked
 *
 * Return: Always 0 (Success)
 */

int main(char *argv[])
{
(void)argc;	
printf("%s\n", argv[0]);
return (0);
}

