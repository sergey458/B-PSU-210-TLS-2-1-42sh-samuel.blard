/*
** EPITECH PROJECT, 2022
** B-PSU-210-TLS-2-1-42sh-samuel.blard
** File description:
** conditionnal
*/

#include <stdio.h>
#include "libmy.h"
#include "project.h"

int get_cmd(minishell_t *mysh, char **cmd, char *sep)
{
    if (my_strcmp(sep, "&&")) {
        exec_command(mysh, cmd);
        return 1;
    }
    else if (my_strcmp(sep, "||")) {
        return (exec_command(mysh, cmd) + 1);
    }
    return 0;
}

void conditions(minishell_t *mysh, char **cmd, char **condition)
{
    for (int i = 0; cmd[i] != NULL; i++) {
        if (condition[i] != NULL)
            get_cmd(mysh, my_str_to_word_array(cmd[i], ' '), condition[i]);
        else
            exec_command(mysh, my_str_to_word_array(cmd[i], ' '));
    }
}