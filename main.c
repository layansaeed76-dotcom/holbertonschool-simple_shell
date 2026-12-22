#include "main.h"

/**
 * main - simple UNIX command interpreter
 * @ac: argument count (unused)
 * @av: argument vector, av[0] is the shell program name
 *
 * Return: exit status of the last command executed
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char **args;
	size_t cap = 0;
	int status = 0;
	int line_no = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
		if (getline(&line, &cap, stdin) == -1)
			break;
		line_no++;
		args = split_line(line);
		if (args == NULL)
			break;
		if (args[0] == NULL)
		{
			free(args);
			continue;
		}
		if (strcmp(args[0], "exit") == 0)
		{
			if (args[1] != NULL)
				status = atoi(args[1]);
			free(args);
			break;
		}
		if (strcmp(args[0], "env") == 0)
		{
			print_env();
			status = 0;
		}
		else
			status = execute(args, av[0], line_no);
		free(args);
	}
	free(line);
	return (status);
}
