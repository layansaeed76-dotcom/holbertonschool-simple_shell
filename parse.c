#include "shell.h"

/**
 * split_line - splits a line into an array of words
 * @line: the line to split (modified in place)
 *
 * Return: NULL-terminated array of words, or NULL on failure
 */
char **split_line(char *line)
{
	char **args, *tok;
	int i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);

	tok = strtok(line, " \t\n");
	while (tok != NULL)
	{
		args[i++] = tok;
		tok = strtok(NULL, " \t\n");
	}
	args[i] = NULL;

	return (args);
}
