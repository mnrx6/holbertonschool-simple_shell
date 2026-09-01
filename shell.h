#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <string.h>

int launch_command(char **command_args, char **env);
int get_args(char *input_line, char **command_args);
char *get_path(char **env);
char *find_command(char *command, char **env);

#endif
