#include "hash_tables.h"
#include <stdio.h>
/**
 * hash_table_print - prints a hash table
 * @ht: pointer to the hash table
 *
 * Description: Prints the key/value pairs in the order they appear in the
 * array, then in list order. Prints nothing if @ht is NULL.
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *curr_node;
	unsigned long int i;
	int print_check;

	i = 0;
	print_check = 0;/*flag to print commas on the second and further prints*/

	if (ht == NULL)
	{
		return;
	}
	printf("{");
	while (i < ht->size)
	{
		curr_node = ht->array[i];
		while (curr_node != NULL)
		{
			if (print_check == 1)
				printf(", ");
			printf("'%s': '%s'", curr_node->key, curr_node->value);
			curr_node = curr_node->next;
			print_check = 1;
		}
		i++;
	}
	printf("}\n");

}
