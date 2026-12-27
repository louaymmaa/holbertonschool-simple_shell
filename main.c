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
	char *args[2];
	int count = 0, status = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) ");
		if (getline(&line, &len, stdin) == -1)
			break;
		count++;
		args[0] = strtok(line, " \t\n");
		args[1] = NULL;
		if (args[0] == NULL)
			continue;
		status = run_command(args, av[0], count);
	}
	free(line);
	return (status);
}
