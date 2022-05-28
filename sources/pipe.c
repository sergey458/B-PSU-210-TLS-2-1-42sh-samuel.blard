/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** Main file for Minishell2 Project
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>
#include "libmy.h"
#include "project.h"
#include <errno.h>

void exec_right_side(minishell_t *mysh, char **cmd, int tube[2])
{
    int status;
	pid_t pid = fork();
	if (pid == 0)
	{
	    dup2(tube[0], STDIN_FILENO);
	    close(tube[1]);
	    close(tube[0]);
		char **command_two = my_str_to_word_array(cmd[1], ' ');
		execute_command(mysh, command_two);
	    exit(0);
	} else {
	    close(tube[0]);
	    close(tube[1]);
	    waitpid(pid, &status, 0);
	}
}

int exec_pipe(minishell_t *mysh, char **cmd)
{
//	my_putstr(cmd[0]);
//	my_putstr(cmd[1]);
	cmd[0] = "ls -la";
	cmd[1] = "grep t";
	char **command_one = my_str_to_word_array(cmd[0], ' ');
	int tube[2];
    int status;

	pipe(tube);
	pid_t pid = fork();
	if (pid == 0) {
		close(tube[0]);
        dup2(tube[1], STDOUT_FILENO);
        execute_command(mysh, command_one);
		exit(0);
	} else {
		exec_right_side(mysh, cmd, tube);
	}
	wait(&status);
	return EXIT_SUCCESS;
}