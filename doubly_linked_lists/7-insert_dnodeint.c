#include "lists.h"
#include <stdlib.h>
/**
 * insert_dnodeint_at_index - function to insert a new node at a given position
 * @h: double pointer to head
 * @idx: the desired position
 * @n: the data to give the new node
 * Return: address to new node
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *counter;
	dlistint_t *new_node;
	dlistint_t *preceding_node;
	dlistint_t *proceeding_node;
	unsigned int i = 0;
	unsigned int total_nodes = 1;
	/*find total number of nodes*/
	counter = *h;
	while (counter != NULL)
	{
		counter = counter->next;
		total_nodes++;
	}
	if (idx > total_nodes - 1)
		return (NULL);
	if (idx == 0)
		new_node = add_dnodeint(h, n);
	else if (idx == (total_nodes - 1))
		new_node = add_dnodeint_end(h, n);
	else
	{
	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);

	preceding_node = *h;
	while (i < idx - 1)
	{
		preceding_node = preceding_node->next;
		i++;
	}
	proceeding_node = preceding_node->next;
	new_node->prev = preceding_node;
	preceding_node->next = new_node;
	new_node->next = proceeding_node;
	proceeding_node->prev = new_node;
	new_node->n = n;
	}
	return (new_node);
}
