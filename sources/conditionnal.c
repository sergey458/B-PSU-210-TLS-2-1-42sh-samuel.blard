/*
** EPITECH PROJECT, 2022
** B-PSU-210-TLS-2-1-42sh-samuel.blard
** File description:
** conditionnal
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>
#include "libmy.h"
#include "project.h"
#include <errno.h>

int exec_cond(minishell_t *mysh, char **array)
{
    pid_t pid = fork();

    if (pid == 0) {
        if (execute_command(mysh, array) == -1) {
            my_putstr(array[0]);
            my_putstr(": Command not found.\n");
            return 1;
        }
    } else {
        wait(NULL);
    }
    return 0;
}

int get_cmd(minishell_t *mysh, char **cmd, char *sep)
{
    if (my_strcmp(sep, "&&")) {
        exec_cond(mysh, cmd);
        return 1;
    }
    else if (my_strcmp(sep, "||")) {
        return (exec_cond(mysh, cmd) + 1);
    }
    return 0;
}

void conditions(minishell_t *mysh, char **cmd, char **condition)
{
    for (int i = 0; cmd[i] != NULL; i++) {
        if (condition[i] != NULL)
            get_cmd(mysh, my_str_to_word_array(cmd[i], ' '), condition[i]);
        else
            exec_cond(mysh, my_str_to_word_array(cmd[i], ' '));
    }
    exit(0);
}