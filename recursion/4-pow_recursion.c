/**
 * _pow_recursion - calculates x raised to the power of y using recursion
 * @x: the base number
 * @y: the exponent
 *
 * Return: x to the power of y, or -1 if y is negative (error)
 */
int _pow_recursion(int x, int y)
{
	if (y < 0)
		return (-1);
	if (y == 0)
		return (1);
	return (_pow_recursion(x, (y - 1)) * x);
}
