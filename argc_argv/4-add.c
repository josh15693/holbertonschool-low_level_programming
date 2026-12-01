#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
/**
 * main - prints sum of positive numbers taken in as arugments
 * @argc: number of arguments
 * @argv: array of arguments
 * Return: 0 success
 */
int main(int argc, char *argv[])
{
	int i = 1;
	int j = 0;
	int sum = 0;

	while (i < argc)
	{
		while (argv[i][j] != '\0')
		{
			if (isdigit(argv[i][j]))
			{
				j++;
			}
			else
			{
			printf("Error\n");
			return (1);
			}
		}
	j = 0;
	sum = sum + atoi(argv[i]);
	i++;
	}
	printf("%d\n", sum);
	return (0);
}

