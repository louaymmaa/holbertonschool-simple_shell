
#include "shell.h"

/**
 * print_env - print the current environment
 *
 * Return: 0 on success
 */
int print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);

	return (0);
}
