#include "lists.h"
#include <stddef.h>
/**
 * get_dnodeint_at_index - gets a node depending on index number
 * @head: pointer to the head of the list
 * @index: index number to nth node
 *
 * Return: NULL
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	if (index < 0)
		return (NULL);

	dlistint_t *current = head;
	unsigned int count = 0;

	while (current != NULL)
	{
		if (count == index)
		{
			return current;
		}
		count++;
		current = current->next;
	}

	return NULL;
}
