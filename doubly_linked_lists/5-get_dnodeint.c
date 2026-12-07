#include "lists.h"
/**
 * get_dnodeint_at_index - returns the nth node of a dlistint_t linked list
 * @head: pointer to the first node of the list
 * @index: index of the node to return, starting at 0
 *
 * Return: the nth node, or NULL if the node does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int node_total = 0;
	unsigned int i = 0;
	dlistint_t *temp;

	if (head == NULL)
	return (NULL);

	temp = head;
	while (temp != NULL)
	{
		temp = temp->next;
		node_total++;
	}
	
	if (node_total < index + 1)
		return (NULL);
	
	
	while (i < index)
	{
		head = head->next;
		i++;
	}
	return (head);
}
