/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** Manage all built_in
*/

#include "project.h"
#include "libmy.h"
#include <stdio.h>

// @brief return the last element of the array
// @param array the array to get the last element from
// @return the last element of the array
static char *r_first(char **array)
{
    int cnt = 0;

    for (cnt = 0; array[cnt] != NULL; cnt++);
    return (array[cnt - 1]);
}

// @brief Launch the built-in
// @param mysh the struct of the shell
// @param str the string to launch
// @param arg the args
// @return if it was or not a built_in
int is_other_builtin(minishell_t *mysh, char *str, char *arg)
{
    if (my_strcmp(str, "exit") == 0) {
        mysh->exit = 1;
        return (1);
    }
    return (0);
}

// @brief Launch the built-in
// @param mysh the struct of the shell
// @param str the string to launch
// @param arg the args
// @return if it was or not a built-in. yes == 1 no == 0
int is_builtin(minishell_t *mysh, char *fonc, char *arg, char *cmd)
{
    if (my_strcmp(fonc, "env") == 0) {
        disp_env(mysh);
        return (1);
    }
    if (my_strcmp(fonc, "setenv") == 0) {
        set_env(mysh, r_first(my_str_split(cmd, ' ')));
        return (1);
    }
    if (my_strcmp(fonc, "unsetenv") == 0) {
        del_env(mysh, r_first(my_str_split(cmd, ' ')));
        return (1);
    }
    if (my_strcmp(fonc, "cd") == 0) {
        do_cd(mysh, arg);
        return (1);
    }
    return (is_other_builtin(mysh, fonc, arg));
}
