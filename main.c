#include "shell.h"

/**
 * main - entry point of the simple shell
 * @ac: argument count
 * @av: argument vector
 *
 * Return: exit status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL, **args;
	size_t size = 0;
	int status = 0, line_no = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		if (getline(&line, &size, stdin) == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		line_no++;
		args = split_line(line);
		if (args == NULL || args[0] == NULL)
		{
			free(args);
			continue;
		}
		if (strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (strcmp(args[0], "env") == 0)
			print_env();
		else
			status = run_command(args, av[0], line_no);
		free(args);
	}
	free(line);
	return (status);
}
