#include "lists.h"
#include <stdlib.h>
/**
 * add_dnodeint_end - adds a new node at the end of a dlistint_t list
 * @head: pointer to the pointer to the head of the list
 * @n: value to store in the new node
 *
 * Return: the address of the new node, or NULL on failure
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new_node;
	dlistint_t *tail;

	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);

	tail = *head;
	if (tail != NULL)
	{
		while (tail->next != NULL)
		{
			tail = (tail)->next;
		}
	(tail)->next = new_node;
	}
	else
	{
		*head = new_node;
	}
	new_node->n = n;
	new_node->next = NULL;
	new_node->prev = tail;
	return (new_node);
}
