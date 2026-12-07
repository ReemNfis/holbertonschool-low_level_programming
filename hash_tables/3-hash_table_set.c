#include <string.h>
#include "hash_tables.h"

/**
 * update_value - updates the value of a key that already exists in a list
 * @x: first node of the list
 * @key: the key to look for
 * @v: the new value, already duplicated
 *
 * Return: 1 if the key was found and updated, 0 otherwise
 */
static int update_value(hash_node_t *x, const char *key, char *v)
{
	while (x != NULL)
	{
		if (strcmp(x->key, key) == 0)
		{
			free(x->value);
			x->value = v;
			return (1);
		}
		x = x->next;
	}
	return (0);
}

/**
 * hash_table_set - adds an element to the hash table, or updates it
 * @ht: the hash table
 * @key: the key, can not be an empty string
 * @value: the value associated with the key, will be duplicated
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *new;
	char *v;
	unsigned long int i;

	if (ht == NULL || key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	v = strdup(value);
	if (v == NULL)
		return (0);

	i = key_index((const unsigned char *)key, ht->size);
	if (update_value(ht->array[i], key, v))
		return (1);

	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
	{
		free(v);
		return (0);
	}

	new->key = strdup(key);
	if (new->key == NULL)
	{
		free(v);
		free(new);
		return (0);
	}
	new->value = v;
	new->next = ht->array[i];
	ht->array[i] = new;
	return (1);
}
