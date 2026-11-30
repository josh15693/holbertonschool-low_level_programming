#include <stdlib.h>
#include <string.h>
#include "lists.h"
/**
 * add_node - adds a new node at the beginning of a list_t list
 * @head: double pointer to the first node of the list
 * @str: string to duplicate into the new node
 *
 * Return: address of the new node, or NULL if it failed
 */
list_t *add_node(list_t **head, const char *str)
{
	unsigned int i = 0;
	list_t *new;

	new = malloc(sizeof(list_t));
		if (new == NULL)
			return (NULL);

	new->str = strdup(str);
		if (new->str == NULL)
		{
			free(new);
			return (NULL);
		}
	while (str[i] != '\0')
	{
		i++;
	}
	new->len = i;
	new->next = *head;
	*head = new;
	return (*head);
}

