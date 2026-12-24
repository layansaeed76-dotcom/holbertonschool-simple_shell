#include "shell.h"

/**
 * get_env_value - gets the value of an environment variable
 * @name: the variable name
 *
 * Return: pointer to the value, or NULL if not found
 */
static char *get_env_value(char *name)
{
	int i;
	size_t len = strlen(name);

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * is_exec - checks that a path is a regular executable file
 * @path: the path to check
 *
 * Return: 1 if executable file, 0 otherwise
 */
static int is_exec(char *path)
{
	struct stat st;

	if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
		return (0);
	return (access(path, X_OK) == 0);
}

/**
 * join_path - builds "dir/cmd"
 * @dir: the directory
 * @cmd: the command name
 *
 * Return: newly allocated string, or NULL on failure
 */
static char *join_path(char *dir, char *cmd)
{
	char *full = malloc(strlen(dir) + strlen(cmd) + 2);

	if (full == NULL)
		return (NULL);
	sprintf(full, "%s/%s", dir, cmd);
	return (full);
}

/**
 * find_command - finds the full path of a command using PATH
 * @cmd: the command name
 *
 * Return: newly allocated full path, or NULL if not found
 */
char *find_command(char *cmd)
{
	char *path, *copy, *dir, *full;

	if (strchr(cmd, '/') != NULL)
		return (is_exec(cmd) ? strdup(cmd) : NULL);

	path = get_env_value("PATH");
	if (path == NULL)
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);

	for (dir = strtok(copy, ":"); dir != NULL; dir = strtok(NULL, ":"))
	{
		full = join_path(dir, cmd);
		if (full != NULL && is_exec(full))
		{
			free(copy);
			return (full);
		}
		free(full);
	}
	free(copy);
	return (NULL);
}
