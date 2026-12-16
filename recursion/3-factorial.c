/**
 * factorial - calculates the factorial of a number using recursion
 * @n: the number to find the factorial of
 *
 * Return: the factorial of n, 1 if n is 0,
 * or -1 if n is negative (error)
 */
int factorial(int n)
{
	if (n < 0)
		return (-1);
	if (n == 0)
		return (1);

	return (factorial(n - 1) * n);
}
