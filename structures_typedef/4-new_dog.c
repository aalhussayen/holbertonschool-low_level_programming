#include "dog.h"
#include <stdlib.h>

/**
 * copy_string - makes a copy of a string in newly allocated memory
 * @s: the string to copy
 *
 * Return: pointer to the copy, or NULL if s is NULL or malloc fails
 */
char *copy_string(char *s)
{
	char *copy;
	int len, i;

	if (s == NULL)
		return (NULL);

	len = 0;
	while (s[len] != '\0')
		len++;

	copy = malloc(sizeof(char) * (len + 1));
	if (copy == NULL)
		return (NULL);

	for (i = 0; i <= len; i++)
		copy[i] = s[i];

	return (copy);
}

/**
 * new_dog - creates a new dog
 * @name: name of the dog
 * @age: age of the dog
 * @owner: owner of the dog
 *
 * Description: stores copies of name and owner
 *
 * Return: pointer to the new dog, or NULL on failure
 */
dog_t *new_dog(char *name, float age, char *owner)
{
	dog_t *d;

	d = malloc(sizeof(dog_t));
	if (d == NULL)
		return (NULL);

	d->name = copy_string(name);
	d->owner = copy_string(owner);

	if ((name != NULL && d->name == NULL) ||
	    (owner != NULL && d->owner == NULL))
	{
		free(d->name);
		free(d->owner);
		free(d);
		return (NULL);
	}

	d->age = age;

	return (d);
}
