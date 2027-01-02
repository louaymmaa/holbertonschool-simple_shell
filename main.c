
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
	size_t len = 0;
	ssize_t input_read;
	char *args[2];
	int count = 0, status = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		input_read = getline(&line, &len, stdin);
		if (input_read == -1)
			break;
		count++;
		if (line[input_read - 1] == '\n')
			line[input_read - 1] = '\0';
		if (line[0] == '\0')
			continue;
		args[0] = line;
		args[1] = NULL;
		status = run_command(args, av[0], count);
	}
	free(line);
	return (status);
}
