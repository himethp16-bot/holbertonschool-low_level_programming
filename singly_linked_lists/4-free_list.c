#include "lists.h"
#include <stdlib.h>
/**
 * free_list - frees a list of list_t
 * @head: pointer to head of list
 *
 * Return: void
 */
void free_list(list_t *head);
{
	list_t current = *head;
	list_t *next_node;

	while (current != NULL)
	{
		next_node = current->next;
		free(current);
		current = next_node;
	}
	*head = NULL;
}
