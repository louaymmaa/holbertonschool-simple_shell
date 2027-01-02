
#include "shell.h"

/**
 * parse_line - split input into arguments
 * @line: input string
 *
 * Return: argument array or NULL on allocation failure
 */
char **parse_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc((strlen(line) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\n");
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}
	args[i] = NULL;

	return (args);
}
