#include "main.h"

/**
 * split_line - splits a line into words
 * @line: line to split (modified in place)
 *
 * Return: NULL-terminated array of words, or NULL on failure
 */
char **split_line(char *line)
{
	char **tokens;
	char *token;
	size_t i = 0;

	tokens = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (tokens == NULL)
		return (NULL);
	token = strtok(line, DELIM);
	while (token != NULL)
	{
		tokens[i] = token;
		i++;
		token = strtok(NULL, DELIM);
	}
	tokens[i] = NULL;
	return (tokens);
}

/**
 * find_command - locates an executable file
 * @cmd: command name or path
 *
 * Return: malloc'd full path of the executable, or NULL if not found
 */
char *find_command(char *cmd)
{
	char *path, *copy, *dir, *full;
	size_t len;

	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, X_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = getenv("PATH");
	if (path == NULL)
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir != NULL)
	{
		len = strlen(dir) + strlen(cmd) + 2;
		full = malloc(len);
		if (full == NULL)
			break;
		snprintf(full, len, "%s/%s", dir, cmd);
		if (access(full, X_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}

/**
 * execute - runs a command in a child process
 * @args: command and its arguments
 * @prog: name of the shell program (for error messages)
 * @line_no: current command number (for error messages)
 *
 * Return: exit status of the command
 */
int execute(char **args, char *prog, int line_no)
{
	char *cmd;
	pid_t pid;
	int status = 0;

	cmd = find_command(args[0]);
	if (cmd == NULL)
	{
		print_error(prog, line_no, args[0]);
		return (127);
	}
	fflush(stdout);
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		free(cmd);
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd, args, environ);
		perror(prog);
		_exit(126);
	}
	waitpid(pid, &status, 0);
	free(cmd);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

/**
 * print_error - prints a "not found" error to stderr
 * @prog: name of the shell program
 * @line_no: current command number
 * @cmd: command that could not be found
 */
void print_error(char *prog, int line_no, char *cmd)
{
	fprintf(stderr, "%s: %d: %s: not found\n", prog, line_no, cmd);
}

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);
}
