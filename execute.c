#include "shell.h"

/**
 * run_command - runs a command in a child process
 * @args: the command and its arguments
 * @name: name of the shell program
 * @count: number of the current line
 *
 * Return: exit status of the command
 */
int run_command(char **args, char *name, int count)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		fprintf(stderr, "%s: %d: %s: not found\n", name, count, args[0]);
		_exit(127);
	}
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}
