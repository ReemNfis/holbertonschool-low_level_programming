#include "hash_tables.h"

/**
 * hash_table_delete - deletes a hash table
 * @ht: the hash table
 */
void hash_table_delete(hash_table_t *ht)
{
	hash_node_t *x;
	hash_node_t *tmp;
	unsigned long int i;

	if (ht == NULL)
		return;

	for (i = 0; i < ht->size; i++)
	{
		x = ht->array[i];
		while (x != NULL)
		{
			tmp = x->next;
			free(x->key);
			free(x->value);
			free(x);
			x = tmp;
		}
	}
	free(ht->array);
	free(ht);
}
