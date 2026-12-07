#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - retrieves the value associated with a key
 * @ht: the hash table to look into
 * @key: the key to look for
 *
 * Return: the value associated with the key, or NULL if it was not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	hash_node_t *x;
	unsigned long int i;

	if (ht == NULL || key == NULL || key[0] == '\0')
		return (NULL);

	i = key_index((const unsigned char *)key, ht->size);

	x = ht->array[i];
	while (x != NULL)
	{
		if (strcmp(x->key, key) == 0)
			return (x->value);
		x = x->next;
	}
	return (NULL);
}
