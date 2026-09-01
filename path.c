#include "shell.h"

/**
 * get_path - gets the PATH environment variable
 * @env: environment variables
 *
 * Return: PATH value, or NULL if not found
 */
char *get_path(char **env)
{
	while (*env != NULL)
	{
		if (strncmp(*env, "PATH=", 5) == 0)
			return (*env + 5);

		env++;
	}

	return (NULL);
}

/**
 * find_command - finds the full path of a command
 * @command: command to search for
 * @env: environment variables
 *
 * Return: full command path, or NULL if not found
 */
char *find_command(char *command, char **env)
{
	char *path;
	char *copy_path;
	char *directory;
	char *full_path;
    size_t command_len;
    char *copy_command;
	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) == 0)
		{
            command_len = strlen(command);
            copy_command = malloc((command_len) + 1);

            if (copy_command == NULL)
                return NULL;

            strcpy(copy_command ,command);

            return copy_command;
        }

		return (NULL);
	}

	path = get_path(env);

	if (path == NULL)
		return (NULL);

	copy_path = malloc(strlen(path) + 1);

	if (copy_path == NULL)
		return (NULL);

	strcpy(copy_path, path);
	directory = strtok(copy_path, ":");

	while (directory != NULL)
	{
		full_path = malloc(strlen(directory) + strlen(command) + 2);

		if (full_path == NULL)
		{
			free(copy_path);
			return (NULL);
		}

		strcpy(full_path, directory);
		strcat(full_path, "/");
		strcat(full_path, command);

		if (access(full_path, X_OK) == 0)
		{
			free(copy_path);
			return (full_path);
		}

		free(full_path);
		directory = strtok(NULL, ":");
	}

	free(copy_path);
	return (NULL);
}
