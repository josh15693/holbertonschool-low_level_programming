#include "hash_tables.h"
#include <string.h>
/**
 * hash_table_get - retrieves a value associated with a key
 * @ht: the hash table to look into
 * @key: the key to look for
 *
 * Return: the value associated with the key, or NULL if the key
 * can't be found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	hash_node_t *index_node;

	if (key == NULL || ht == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);

	if (ht->array[index] == NULL)
		return (0);

	index_node = ht->array[index];

	while ((index_node != NULL && strcmp(index_node->key, key) != 0))
	{
		index_node = index_node->next;
	}
	if (index_node != NULL)
		return (index_node->value);
	else
		return (0);
}
