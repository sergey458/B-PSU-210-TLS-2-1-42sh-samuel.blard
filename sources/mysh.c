/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** Main file for 42sh
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>
#include "libmy.h"
#include "project.h"
#include <errno.h>

int execute_command(minishell_t *mysh, char **array)
{
    char *path = NULL;
    int f = 0;
    int x = 0;
    int cringe = 0;
    int returned = 0;

    for (; array[cringe] && strlen(array[cringe]) != 0; cringe++);
    array[cringe] = NULL;
    for (int cnt = 0; mysh->path[cnt]; cnt++) {
        path = my_concat_dir(mysh->path[cnt], array[0]);
        if (access(path, F_OK) == 0 && access(path, X_OK) == 0) {
            execve(path, array, transform_list_array(mysh));
            return (0);
        }
        free(path);
    }
    return (-1);
}

// @brief execute the command using execve
// @param @param the struct for the shell
// @param array containing the command and its arguments
void exec_command(minishell_t *mysh, char **array)
{
    pid_t pid = fork();

    if (pid == 0) {
        if (execute_command(mysh, array) == -1) {
            my_putstr(array[0]);
            my_putstr(": Command not found.\n");
            exit(0);
        }
    } else {
        wait(NULL);
    }
}

// @brief take a string and execute it
// @param mysh the struct for the shell
// @param str the string to execute
// @param byte_read the number of bytes read
// @return if it was or not a built_in
int did_getline_work(minishell_t *mysh, char *str, int byte_read)
{
    char **array = NULL;
    args_separator_t argt;
    int cnt = 0;

    if (byte_read <= 0 || str[0] == '\0') {
        my_putstr("exit\n");
        exit(0);
    }
    str[my_strlen(str) - 1] = '\0';
    array = my_str_to_word_array(str, ' ');
    if (is_builtin(mysh, array[0], array[1], str) == 1)
        return (1);
    argt = get_each_command(str);
    if (argt.args[0] == NULL)
        exec_command(mysh, array);
    else {
        conditions(mysh, argt.args, argt.action_to_do);
        /*Appelle ta fonction ici
        //affiche tous les args of argt
        for (cnt = 0; argt.args[cnt]; cnt++) {
            printf("%s\n", argt.args[cnt]);
        }
        //affiche tous les action to do of argt
        for (cnt = 0; argt.action_to_do[cnt]; cnt++) {
            //printf("%s\n", argt.action_to_do[cnt]);
            printf("");
        }*/
    }
    return (1);
}

// @brief Main minishell fonction
// @param argc the number of arguments
// @param argv the arguments
// @param env the environment
// @return the exit code
int mish(int argc, char **argv, char **env)
{
    minishell_t *mysh_struct;
    int byte_read = 0;
    size_t size = 0;
    char *str = NULL;

    mysh_struct = malloc(sizeof(minishell_t));
    init_struct(mysh_struct, env);
    while (mysh_struct->exit == 0) {
        if (isatty(0) == 1)
            my_putstr("$> ");
        byte_read = getline(&str, &size, stdin);
        str[my_strlen(str)] = '\0';
        did_getline_work(mysh_struct, str, byte_read);
    }
    return (0);
}

int main(int argc, char **argv, char **env)
{
    return (mish(argc, argv, env));
}
