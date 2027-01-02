
#include "shell.h"

/**
 * run_command - execute a command in a child process
 * @args: command and arguments
 * @name: shell program name
 * @count: current input line number
 *
 * Return: command exit status
 */
int run_command(char **args, char *name, int count)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		if (errno == EACCES)
		{
			fprintf(stderr, "%s: %d: %s: Permission denied\n", name,
				count, args[0]);
			_exit(126);
		}
		fprintf(stderr, "%s: %d: %s: not found\n", name, count,
			args[0]);
		_exit(127);
	}
	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
		{
			perror(name);
			return (1);
		}
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
