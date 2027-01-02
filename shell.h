#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <sys/stat.h>

extern char **environ;

char **parse_line(char *line);
char *get_path(void);
char *find_command(char *command);
int run_command(char **args, char *name, int count);

#endif /* SHELL_H */
