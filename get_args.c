#include "shell.h"
/**
 * get_args - splits input into arguments
 * @input_line: input from the user
 * @command_args: array to store arguments
 *
 * Return: number of arguments
 */
int get_args(char *input_line, char **command_args)
{
	char *command;
	int next_arg;

	next_arg = 0;
	command = strtok(input_line, " ");

	while (command != NULL)
	{
		command_args[next_arg] = command;
		next_arg++;
		command = strtok(NULL, " ");
	}

	command_args[next_arg] = NULL;

	return (next_arg);
}
