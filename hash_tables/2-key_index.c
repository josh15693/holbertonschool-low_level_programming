#include "hash_tables.h"
/**
 * key_index - Gets the index at which a key/value pair should be stored.
 * @key: The key to hash.
 * @size: The size of the hash table's array.
 *
 * Return: The index where the key/value pair should be stored.
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;
	unsigned long int index;

	hash = hash_djb2(key);
	index = hash % size;

	return (index);
}
