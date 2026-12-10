#include "hash_tables.h"
#include <stdlib.h>

void hash_table_delete(hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *curr_node;
	hash_node_t *temp_node;

	i = 0;
	if (ht == NULL)
		return;
	while (i < ht->size)
	{
		curr_node = ht->array[i];
		while (curr_node != NULL)
		{
			temp_node = curr_node->next;
			free(curr_node->key);
			free(curr_node->value);
			free(curr_node);
			curr_node = temp_node;
		}
		i++;
	}
	free(ht->array);
	free(ht);
}
