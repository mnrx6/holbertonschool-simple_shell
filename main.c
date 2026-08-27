#include "shell.h"
/**
 * main - runs the simple shell
 * @argc: number of arguments
 * @argv: argument values
 * @env: environment variables
 *
 * Return: 0 on success
 */
int main(int argc, char **argv, char **env)
{
	char *input_line;
	size_t input_size;
	ssize_t chars_read;
	char *command;

	/* Avoid unused parameter warnings */
	(void)argc;
	(void)argv;

	input_line = NULL;
	input_size = 0;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) ");

		chars_read = getline(&input_line, &input_size, stdin);

		if (chars_read == -1)
			break;

		if (input_line[chars_read - 1] == '\n')
			input_line[chars_read - 1] = '\0';

		command = strtok(input_line, " ");

		if (command == NULL)
			continue;

		launch_command(command, env);
	}

	free(input_line);
	return (0);
}
