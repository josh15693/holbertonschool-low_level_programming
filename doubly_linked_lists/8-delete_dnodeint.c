#include "lists.h"
#include <stdlib.h>
/**
 * delete_dnodeint_at_index - deletes the node at a given index
 * @head: double pointer to the first node of the list
 * @index: index of the node to delete, starting at 0
 *
 * Return: 1 on success, -1 on failure
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *counter;
	dlistint_t *node_to_remove;
	dlistint_t *preceding_node;
	dlistint_t *proceeding_node;
	unsigned int node_count = 0;
	unsigned int i = 0;
	
	if (*head == NULL)
		return (-1);
	counter = *head;
	for (node_count = 0; counter != NULL; node_count++)
		counter = counter->next;
	if (index > node_count - 1)
		return (-1);

	node_to_remove = *head;
	while (i < index)
	{
		node_to_remove = node_to_remove->next;
		i++;
	}
	preceding_node = node_to_remove->prev;
	proceeding_node = node_to_remove->next;
	free(node_to_remove);
	if (index == 0)
	{
		if (node_count > 1)
		{	proceeding_node->prev = NULL;
			*head = proceeding_node;
		}
		else
			*head = NULL;
	}
	else if (index == node_count - 1)
		preceding_node->next = NULL;
	else
	{
		preceding_node->next = proceeding_node;
		proceeding_node->prev = preceding_node;
	}
	return (1);
}
