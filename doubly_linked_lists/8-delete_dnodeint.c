#include "lists.h"
#include <stdlib.h>
/**
 * delete_dnodeint_at_index - delete a node at a given index
 * @head: double pointer to head of list
 * @index: index of the node to delete
 *
 * Return: 1 if succeeded, otherwise -1
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *curr;
	unsigned int i;

	if (head == NULL || *head == NULL)
		return (-1);

	curr = *head;

	i = 0;

	while ( curr != NULL && i < index)
	{
		curr = curr->next;
		i++;
	}

	if (curr == NULL)
		return (-1);
	if (*head == curr)
	{
		*head = curr->next;
		if (*head != NULL)
	       		(*head)->prev = NULL;
	}
	else
	{
		curr->prev->next = curr->next;
		if (curr->next != NULL)
			curr->next->prev = curr->prev;
	}
	free(curr);
	return (1);
}	
