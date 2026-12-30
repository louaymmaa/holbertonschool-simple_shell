#include "shell.h"

/**
 * main - simple UNIX command line interpreter
 * @ac: number of arguments
 * @av: array of arguments
 *
 * Return: status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	size_t len = 0;
	char *args[MAX_ARGS];
	int i, count = 0, status = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) ");
		if (getline(&line, &len, stdin) == -1)
			break;
		count++;
		i = 0;
		args[i] = strtok(line, " \t\n");
		while (args[i] != NULL && i < MAX_ARGS - 1)
			args[++i] = strtok(NULL, " \t\n");
		args[i] = NULL;
		if (args[0] == NULL)
			continue;
		status = run_command(args, av[0], count);
	}
	free(line);
	return (status);
}
