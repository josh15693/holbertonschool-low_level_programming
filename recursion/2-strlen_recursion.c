/**
 * _strlen_recursion - return the length of string
 * @s: string to count length of 
 * Return: length of string (as int)
 */
int _strlen_recursion(char *s)
{
	if (s[0] == '\0')
		return (0); 
	
	return (_strlen_recursion(&s[1]) + 1);
}
