#include "lists.h"
#include <stdlib.h>
/**
 * hash_table_create - pointer to create a hash table
 * @size: size of array
 *
 * Return: pointer to created table or NULL if failed
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *table = malloc(sizeof(hash_table_t));

	if (table == NULL)
		return (NULL);
	else
		return (*table);
}
