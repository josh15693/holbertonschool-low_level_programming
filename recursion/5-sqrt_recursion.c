/**
 * helper - searches for the natural square root of a number
 * @n: the number to find the square root of
 * @x: the current guess
 *
 * Return: the natural square root of n, or -1 if it has none
 */
int helper(int n, int x)
{
	if (x * x == n)
		return (x);
	if (x * x > n)
		return (-1);
	else
		return (helper(n, x + 1));
}
/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: the number to find the square root of
 *
 * Return: the natural square root of n, or -1 if it has none
 */
int _sqrt_recursion(int n)
{
	return (helper(n, 0));
}
