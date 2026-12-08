#include "hash_tables.h"
/**
 * key_index - returns index value pointed to by key
 * @key: pointer to the key
 * @size: size of the array
 *
 * Return: index represented by key value
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long hash_value = hash_djb2(key);

	return (hash_value % size);
}
