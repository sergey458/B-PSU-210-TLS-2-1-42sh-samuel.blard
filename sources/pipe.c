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

#define LENGTH_MSG 500

char message[LENGTH_MSG] = "";

void execute_array(char **command_two, char *array, minishell_t *mysh)
{
	int pid;
	//for (int i = 0; command_two[i] != NULL; i++) {
		command_two[0] = array;
		pid = fork();
		if (pid == 0) {
			execute_command(mysh, command_two);
			exit(0);
		}
	//}
}

void job(int * tube) {
	int tid = getpid();
	int i = 5;
	while (i > 0) {
		if (read(*tube, message, LENGTH_MSG) > 0) {
			printf("Message du processus [%i] : %s", tid, message);
			break;
		}
		sleep(1);
	}
}
void waitForAll() {
	int status;
	pid_t pid;
	int n = 0;
	while (n < 1) {
		pid = wait(&status);
		n++;
	}
}

int exec_pipe(minishell_t *mysh, char **cmd)
{
	cmd[0] = "ls -la";
	cmd[1] = "grep t";
	char **command_one = my_str_to_word_array(cmd[0], ' ');
	for (int i = 0; i < 1; i++) {
		int tube[2];
		pipe(tube);
		pid_t pid = fork();
		if (pid != 0) {
	    	pid = fork();
	    	if (pid == 0)
	    	{
	    	    dup2(tube[0], STDIN_FILENO);
	    	    close(tube[1]);
	    	    close(tube[0]);
				char **command_two = my_str_to_word_array(cmd[1], ' ');
				execute_command(mysh, command_two);
	    	    exit(0);
	    	} else {
	    	    int status;
	    	    close(tube[0]);
	    	    close(tube[1]);
	    	    waitpid(pid, &status, 0);
	    	}
		} else {
			wait(NULL);
            dup2(tube[1], STDOUT_FILENO);
			close(tube[0]);
            execute_command(mysh, command_one);
			exit(0);
		}
	}
	waitForAll();
	return EXIT_SUCCESS;
}