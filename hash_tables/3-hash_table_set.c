#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>
/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, will be duplicated
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *index_node;
	hash_node_t *new_node;

	if (key == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	
	index_node = ht->array[index];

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
	/*need to find length of string, as you can't put a pointer in (only points to the FIRST address of array)*/
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (0);
	}
	ht->array[index] = new_node; /*make the head point to the malloc'd new_node*/
	new_node->next = index_node; /*sets next to either NULL (if its a new list) or next node if its filled*/
	/* strcpy(dest, src): copy the TEXT into our own malloc'd blocks,
	 * so the node owns its data and doesn't depend on the caller's strings */
	strcpy(new_node->value, value);
	strcpy(new_node->key, key);
	return (1);
}
