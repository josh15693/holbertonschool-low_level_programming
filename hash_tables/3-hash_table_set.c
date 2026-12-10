#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>
/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, will be duplicated
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *new_node, *tmp;

	if (key == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);
	;
	for (tmp = ht->array[index]; tmp != NULL; tmp = tmp->next)
	{
		if (strcmp(tmp->key, key) == 0)
		{
			free(tmp->value);
			tmp->value = malloc(strlen(value) * sizeof(char) + 1);
				if (tmp->value == NULL)
					return (0);
			strcpy(tmp->value, value);
			return (1);
		}
	}
	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (0);
	new_node->key = malloc(strlen(key) * sizeof(char) + 1);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (0);
	}
	new_node->value = malloc(strlen(value) * sizeof(char) + 1);
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (0);
	}
	new_node->next = ht->array[index];
	ht->array[index] = new_node; /*make the head point to the malloc'd new_node*/
	strcpy(new_node->value, value); /*strcpy so the node OWNS the data*/
	strcpy(new_node->key, key);
	return (1);
}
