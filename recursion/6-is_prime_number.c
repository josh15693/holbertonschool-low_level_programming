/**
 * helper - checks for divisors of a number, counting down
 * @n: the number to test
 * @i: the current divisor being tested
 *
 * Return: 1 if n is prime, otherwise 0
 */
int helper(int n, int i)
{
	if (n < 2)
		return (0);
	if (i == 1)
		return (1);
	if ((n % i) == 0)
		return (0);
	else
		return (helper(n, i - 1));
}
/**
 * is_prime_number - checks if an integer is a prime number
 * @n: the number to test
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	int i = n - 1;

	return (helper(n, i));
}
