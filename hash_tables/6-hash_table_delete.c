#include "hash_tables.h"
#include <stdlib.h>
/**
 * hash_table_delete - deletes a hash table
 * @ht: pointer to the hash table
 *
 * Return: Void
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int i;

	if (ht == NULL)
		return;
	i = 0;

	while (i < ht->size)
	{
		hash_node_t *current = ht->array[i];

		while (current != NULL)
		{
			hash_node_t *temp = current;

			current = current->next;

			free(temp->key);
			free(temp->value);

			free(temp);
		}
		i++;
	}
	free(ht->array);
	free(ht);
}
