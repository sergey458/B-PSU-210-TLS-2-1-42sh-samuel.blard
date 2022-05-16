/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** Manage all built_in
*/

#include "project.h"
#include "libmy.h"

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
int is_builtin(minishell_t *mysh, char *fonc, char *arg)
{
    if (my_strcmp(fonc, "env") == 0) {
        disp_env(mysh);
        return (1);
    }
    if (my_strcmp(fonc, "setenv") == 0) {
        set_env(mysh, arg);
        return (1);
    }
    if (my_strcmp(fonc, "unsetenv") == 0) {
        del_env(mysh, arg);
        return (1);
    }
    if (my_strcmp(fonc, "cd") == 0) {
        do_cd(mysh, arg);
        return (1);
    }
    return (is_other_builtin(mysh, fonc, arg));
}
