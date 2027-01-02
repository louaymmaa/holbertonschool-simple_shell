# Simple Shell

A simple UNIX command-line interpreter written in C as part of the Holberton School curriculum.

## Description

This project implements a basic shell that reads user commands, searches for executables, creates child processes, and executes commands.

## Features

- Interactive and non-interactive modes.
- Execution of commands with arguments.
- PATH environment variable handling.
- Error handling.
- End-of-file handling (Ctrl+D).
- Built-in commands: `exit` and `env`.

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```bash
./hsh
```

Non-interactive mode:

```bash
echo "ls -l" | ./hsh
```

## Built-in Commands

| Command | Description |
|---|---|
| `exit` | Terminates the shell. |
| `env` | Prints the current environment variables. |

## Project Files

| File | Description |
|---|---|
| `main.c` | Main shell loop and command handling. |
| `parse.c` | Input parsing and tokenization. |
| `execute.c` | Process creation and command execution. |
| `path.c` | Executable lookup using PATH. |
| `builtins.c` | Built-in command implementation. |
| `shell.h` | Header file and function prototypes. |
| `man_1_simple_shell` | Shell manual page. |
| `AUTHORS` | Project contributors. |

## Limitations

The shell does not support pipes, redirections, command chaining, or advanced quoting.

## Authors

See the AUTHORS file.
