#include "shell.h"

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}

/**
 * run_command - runs a command (fork only if it exists)
 * @args: NULL-terminated array of words
 * @prog: name of the shell (argv[0])
 * @line_no: current line number, used in error messages
 *
 * Return: exit status of the command
 */
int run_command(char **args, char *prog, int line_no)
{
	char *path;
	pid_t pid;
	int status = 0;

	path = find_command(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", prog, line_no, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(prog);
		_exit(126);
	}
	waitpid(pid, &status, 0);
	free(path);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
