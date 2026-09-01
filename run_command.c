#include "shell.h"
/**
 * launch_command - runs a command
 * @command_args: command and its arguments
 * @env: environment variables
 *
 * Return: 0 on success, -1 on failure
 */
int launch_command(char **command_args, char **env)
{
	pid_t child_pid;
	int status;
	char *command_path;

	command_path = find_command(command_args[0], env);


	if(command_path == NULL)
		return (127);

	child_pid = fork();

	if (child_pid == -1)
	{
		perror("fork");
		free(command_path);
		return (-1);
	}
	else if (child_pid == 0)
	{
		if (execve(command_path, command_args, env) == -1)
		{
			perror("execve");
			_exit(127);
		}
	}
	else
	{
		wait(&status);
		if (WIFEXITED(status))
			status = WEXITSTATUS(status);

		free(command_path);
	}

	return (status);
}
