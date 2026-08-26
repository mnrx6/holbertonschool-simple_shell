#include "shell.h"
/**
 * launch_command - runs a command
 * @command: command to execute
 * @env: environment variables
 *
 * Return: 0 on success, -1 on failure
 */
int launch_command(char *command, char **env)
{
	pid_t child_pid;
	int status;

	child_pid = fork();

	if (child_pid == -1)
	{
		perror("fork");
		return (-1);
	}
	else if (child_pid == 0)
	{
		char *args[2];

		args[0] = command;
		args[1] = NULL;

		if (execve(command, args, env) == -1)
		{
			perror("execve");
			_exit(127);
		}
	}
	else
	{
		wait(&status);
	}

	return (0);
}
