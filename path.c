
#include "shell.h"

/**
 * get_path - retrieve PATH from the environment
 *
 * Return: PATH value or NULL
 */
char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * build_path - construct an executable path
 * @dir: directory
 * @command: command name
 *
 * Return: allocated path or NULL
 */
static char *build_path(char *dir, char *command)
{
	char *full_path;

	if (*dir == '\0')
		dir = ".";
	full_path = malloc(strlen(dir) + strlen(command) + 2);
	if (full_path == NULL)
		return (NULL);

	strcpy(full_path, dir);
	strcat(full_path, "/");
	strcat(full_path, command);

	return (full_path);
}

/**
 * is_executable - check whether a file is executable
 * @path: file path
 *
 * Return: 1 if executable, otherwise 0
 */
static int is_executable(char *path)
{
	struct stat st;

	if (stat(path, &st) == -1)
		return (0);
	return (S_ISREG(st.st_mode) && access(path, X_OK) == 0);
}

/**
 * find_command - search for a command in PATH
 * @command: command name
 *
 * Return: allocated executable path or NULL
 */
char *find_command(char *command)
{
	char *path, *copy, *dir, *next, *full_path;

	if (strchr(command, '/') != NULL)
	{
		if (is_executable(command))
			return (strdup(command));
		return (NULL);
	}
	path = get_path();
	if (path == NULL)
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = copy;
	while (dir != NULL)
	{
		next = strchr(dir, ':');
		if (next != NULL)
			*next++ = '\0';
		full_path = build_path(dir, command);
		if (full_path == NULL)
			break;
		if (is_executable(full_path))
		{
			free(copy);
			return (full_path);
		}
		free(full_path);
		dir = next;
	}
	free(copy);
	return (NULL);
}
