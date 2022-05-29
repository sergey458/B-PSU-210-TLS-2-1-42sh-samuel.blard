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
#include <fcntl.h>
#include <unistd.h>
#include "libmy.h"
#include "project.h"
#include <errno.h>

static int counter(char **cond, char *to_find, int start)
{
    int counter = 0;

    for (int i = start; cond[i] != NULL; i++, counter++) {
        if (strcmp(cond[i], to_find) != 0)
            break;
    }
    return counter;
}

void exec_cond(minishell_t *mysh, char **array, int *status)
{
    int fd = 0;
    pid_t pid = fork();

    if (pid == 0) {
        if (execute_command(mysh, array) == -1) {
            my_putstr(array[0]);
            my_putstr(": Command not found.\n");
            fd = open(".temp", O_RDWR | O_CREAT | O_TRUNC, 0644);
        }
        close(fd);
        exit(0);
    } else {
        wait(NULL);
    }
}

int get_cmd(minishell_t *mysh, char **cmd, char *sep, int count_or)
{
    int fd = 0;
    int *status;

    if (my_strcmp(sep, "&&") == 0)
        exec_cond(mysh, cmd, status);
    if (my_strcmp(sep, "||") == 0) {
        exec_cond(mysh, cmd, status);
        fd = open(".temp", O_RDONLY);
        if (fd == -1)
            return count_or;
        close(fd);
        remove(".temp");
    }
    return 0;
}

static int get_pipe(minishell_t *mysh, char **cmd, int count_pipe)
{
    char **cmd_pipe = NULL;

    cmd_pipe = malloc(sizeof(char *) * (count_pipe + 2));
    cmd_pipe[count_pipe + 1] = NULL;
    for (int i = 0; i < count_pipe + 1; i++) {
        cmd_pipe[i] = my_strcopy(cmd[i]);
    }
    exec_pipe(mysh, cmd_pipe);
    return count_pipe;
}

void conditions(minishell_t *mysh, char **cmd, char **condition)
{
    int status = 0;

    for (int i = 0; cmd[i] != NULL; i++) {
        if (my_strcmp(condition[i], "|") == 0 && cmd[i +
        counter(condition, "|", i)] != NULL)
            i = i + get_pipe(mysh, cmd, counter(condition, "|", i));
        else if (condition[i] != NULL)
            i = i + get_cmd(mysh, my_str_to_word_array(cmd[i], ' '),
            condition[i], counter(condition, "||", i));
        else
            exec_cond(mysh, my_str_to_word_array(cmd[i], ' '), &status);
        remove(".temp");
    }
}
