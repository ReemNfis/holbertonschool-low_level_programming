#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: address of the pointer to the first node
 * @idx: index where the new node should be added, starting from 0
 * @n: value to store in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *a;
	dlistint_t *new;
	unsigned int i = 0;

	if (idx == 0)
		return (add_dnodeint(h, n));

	a = *h;
	while (a != NULL && i < idx - 1)
	{
		a = a->next;
		i++;
	}
	if (a == NULL)
		return (NULL);

	if (a->next == NULL)
		return (add_dnodeint_end(h, n));

	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);
	new->n = n;

	new->prev = a;
	new->next = a->next;
	a->next = new;
	new->next->prev = new;
	return (new);
}
