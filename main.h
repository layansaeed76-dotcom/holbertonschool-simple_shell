#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define DELIM " \t\r\n\a"
#define PROMPT "#cisfun$ "

extern char **environ;

char **split_line(char *line);
char *find_command(char *cmd);
int execute(char **args, char *prog, int line_no);
void print_error(char *prog, int line_no, char *cmd);
void print_env(void);

#endif /* MAIN_H */
