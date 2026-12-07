#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *x;
	unsigned long int i;
	int first = 1;

	if (ht == NULL)
		return;

	printf("{");
	for (i = 0; i < ht->size; i++)
	{
		x = ht->array[i];
		while (x != NULL)
		{
			if (first == 0)
				printf(", ");
			printf("'%s': '%s'", x->key, x->value);
			first = 0;
			x = x->next;
		}
	}
	printf("}\n");
}
