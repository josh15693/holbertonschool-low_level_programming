#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include "lists.h"
/**
 * print_list - prints all the elements of a list_t list
 * @h: pointer to the first node of the list
 *
 * Description: prints "[0] (nil)" if a node's str is NULL
 *
 * Return: the number of nodes
 */
size_t print_list(const list_t *h)
{
	size_t i = 0;

	while (h != NULL)
	{
	if (h->str == NULL)
	{
		printf("[0] (nil)\n");
	}
	else
	{
	printf("[%u] %s\n", h->len, h->str);
	}
	h = h->next;
	i++;
	}
	return (i);
}

