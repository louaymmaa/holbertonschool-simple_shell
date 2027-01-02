
#include "shell.h"

/**
 * wait_for_child - wait for a child process
 * @pid: child process ID
 * @name: shell program name
 *
 * Return: child exit status
 */
static int wait_for_child(pid_t pid, char *name)
{
	int status;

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
	char *path;
	int code;

	path = find_command(args[0]);
	if (path == NULL)
	{
		if (strchr(args[0], '/') && access(args[0], F_OK) == 0)
		{
			fprintf(stderr, "%s: %d: %s: Permission denied\n", name,
				count, args[0]);
			return (126);
		}
		fprintf(stderr, "%s: %d: %s: not found\n", name, count,
			args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		code = errno == ENOENT ? 127 : 126;
		perror(name);
		_exit(code);
	}
	free(path);
	return (wait_for_child(pid, name));
}
