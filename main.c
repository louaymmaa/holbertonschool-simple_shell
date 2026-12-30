#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
int main()
{
	int inactive_or_non;
	char *line;
	size_t line_buffer_len;
	ssize_t input_read;
	pid_t child_is_created;
	char *argv[2];
	extern char **environ;
	while (1) {
		if (isatty(STDIN_FILENO) == 1) {
			printf("prompt");
		}
		line = NULL;
		line_buffer_len = 0;
		input_read = getline(&line, &line_buffer_len, stdin);
		if (input_read == -1) { // this is EOF
			printf("this is EOF or error");
			break;
		}
		if (line[input_read - 1] == '\n') {
			line[input_read - 1] = '\0';
		}
		if (access(line, X_OK) == -1) {
			perror("access");
		} else if (access(line, X_OK) == 0) {
			child_is_created = fork();
			if (child_is_created < 0) {
				perror("fork");
			} else if (child_is_created == 0) {
				argv[0] = line;
				argv[1] = NULL;
				execve(line, argv, environ);
			}
			free(line);
			exit(EXIT_FAILURE);
		}
		return 0;
	}
}
