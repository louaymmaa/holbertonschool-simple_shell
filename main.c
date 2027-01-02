
#include "shell.h"

/**
 * main - simple UNIX command line interpreter
 * @ac: argument count
 * @av: argument vector
 *
 * Return: status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	int count = 0, status = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		if (getline(&line, &len, stdin) == -1)
			break;
		count++;
		args = parse_line(line);
		if (args == NULL)
		{
			perror(av[0]);
			free(line);
			return (1);
		}
		if (args[0] && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (args[0] && strcmp(args[0], "env") == 0)
			status = print_env();
		else if (args[0] != NULL)
			status = run_command(args, av[0], count);
		free(args);
	}
	free(line);
	return (status);
}
