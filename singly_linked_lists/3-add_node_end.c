#include <string.h>
#include "lists.h"
#include <stdlib.h>
#include <string.h>

list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new;
	list_t *temp;
	unsigned int i = 0;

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
		i++;
	new->len = i;
	new->next = NULL;
	
	if (*head == NULL)
	{
		*head = new;
		return (new);	
	}
	else
	{
		temp = *head;
		while (temp->next != NULL)
		{
			temp = temp->next;
		}
		temp->next = new;
		return (new);
	}
}

