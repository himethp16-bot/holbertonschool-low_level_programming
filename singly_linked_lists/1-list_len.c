#include "lists.h"
#include <stdio.h>
#include <stdlib.h>
/**
 * list_len - Calculates the length of a list_t list.
 * @h: Pointer to the head of the list
 *
 * Return: The number of elements in the list
 */
size_t list_len(const list_t *h)
{
	int count = 0;

	while (h != NULL)
	{
		count++;
		h = h->next;
	}
	return (count);
}
