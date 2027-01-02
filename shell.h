#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

extern char **environ;
#define MAX_ARGS 1024

void split_line(char *line, char **args);
int run_command(char **args, char *name, int count);

#endif /* SHELL_H */
