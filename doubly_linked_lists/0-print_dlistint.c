#include "lists.h"
#include <stdio.h>
/**
 * print_dlistint - Prints all the elements of a dlistint_t list
 * @h: Pointer to the head of the list 
 *
 * Return: The number of elements in the list
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		if (h->str == NULL)
			printf("[0] (nil)\n");
		else 
			printf("[%u] %s\n", h->len, h->str);

		h = h->next;
		count++;
	}
	return(count);
}
