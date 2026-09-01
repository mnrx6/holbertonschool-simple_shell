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
	char *command_args[80];
	int next_arg;
	int status;
	int command_count;

	/* Avoid unused parameter warnings */
	(void)argc;

	input_line = NULL;
	input_size = 0;
	status = 0;
	command_count = 0;
	int i;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("($) ");

		chars_read = getline(&input_line, &input_size, stdin);

		if (chars_read == -1)
			break;

		if (input_line[chars_read - 1] == '\n')
			input_line[chars_read - 1] = '\0';

		next_arg = get_args(input_line, command_args);

		if (next_arg == 0)
			continue;
		command_count++;
		if(strcmp(command_args[0], "exit") == 0)
		{
			free(input_line);
			return (status);
		}

		i = 0;
		if(strcmp(command_args[0], "env") == 0)
		{
			while (env[i])
			{
				printf("%s\n", env[i]);
				i++;
			}
			continue;
		}

		status = launch_command(command_args, env);

		if(status == 127)
			fprintf(stderr, "%s: %d: %s: not found\n"
				,argv[0], command_count, command_args[0] );
	}


	free(input_line);
	return (status);
}
