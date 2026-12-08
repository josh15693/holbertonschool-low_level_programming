#include "lists.h"
#include <stdlib.h>

dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *tail;
	dlistint_t *new_node;
	dlistint_t *preceding_node;
	dlistint_t *proceeding_node;
	unsigned int i = 0;
	unsigned int total_nodes = 1;
	/*find total number of nodes*/
	tail = *h;
	while (tail->next != NULL)
	{
		tail = tail->next;
		total_nodes++;
	}
	/*guard against idx being BEYOND the last node*/  
	if (idx > total_nodes - 1)
		return (NULL);
	/*create new_node depending on whether idx is first, last or in the middle*/
	if (idx == 0)
	{
		new_node = add_dnodeint(h, n);
	}
	else if (idx == (total_nodes - 1))
	{
		new_node = add_dnodeint_end(h, n);
	}
	else
	{
	/*malloc new_node and guard*/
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
