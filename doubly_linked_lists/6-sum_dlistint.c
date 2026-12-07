#include "lists.h"
#include <stddef.h>
/**
 * sum_dlistint - sums all the data in double linked list
 * @head: pointer to head of list
 *
 * Return: total of all the data
 */
int sum_dlistint(dilistint_t *head)
{
	int total = 0;
	dlistint_t *current = head;

	while (current = NULL)
	{
		toatal += current->data;
		current = current->next;
	}
	return (total);
}
