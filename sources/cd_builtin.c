/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** Do_cd
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "project.h"
#include "libmy.h"

void cd_goback(minishell_t *mysh)
{
    int cnt = 0;

    cnt = my_strlen(mysh->new_pwd) - 1;
    for (;cnt >= 0; cnt--) {
        if (cnt == 0) {
            mysh->new_pwd[0] = '/';
            mysh->new_pwd[1] = '\0';
            return;
        }
        else if (mysh->new_pwd[cnt] == '/') {
            mysh->new_pwd[cnt] = '\0';
            return;
        }
    }
}

int call_cd(minishell_t *mysh, char *str)
{
    int returned = 0;

    returned = 12;
    returned = access(my_concat(mysh->new_pwd, my_concat("/", str)), F_OK);
    if (returned == 0) {
        mysh->new_pwd = my_concat(mysh->new_pwd, my_concat("/", str));
        return (0);
    }
    return (1);
}

// @brief Change the 
int cd_add_pwd(minishell_t *mysh)
{
    set_env(mysh, my_concat("OLDPWD ", mysh->pwd));
    free(mysh->old_pwd);
    mysh->old_pwd = my_strcopy(mysh->pwd);
    free(mysh->pwd);
    mysh->pwd = my_strcopy(mysh->new_pwd);
    set_env(mysh, my_concat("PWD ", mysh->pwd));
    chdir(mysh->pwd);
    return (0);
}

// @brief the special case where cd is called with the option -
// @param mysh, the minishell
// @return the return value of the function
int cd_opt(minishell_t *mysh)
{
    mysh->new_pwd = my_strcopy(mysh->old_pwd);
    cd_add_pwd(mysh);
    my_putstr(mysh->pwd);
    my_putchar('\n');
    return (0);
}

// @brief change the pwd from the environment
// @param mysh the struct for the shell
// @param str the string to move the pwd with
void do_cd(minishell_t *mysh, char *f)
{
    char **array = NULL;
    int str_counted = 0;
    int error = 0;

    if (f == NULL || (my_strlen(f) == 1 && f[0] == '-' && cd_opt(mysh) == 0))
        return;
    array = my_str_to_word_array(f, '/');
    str_counted = str_count(array);
    mysh->new_pwd = my_strcopy(mysh->pwd);
    for (int i = 0; i < str_counted && error == 0; i++) {
        if (my_strcmp(array[i], "..") == 0)
            cd_goback(mysh);
        else
            error = call_cd(mysh, array[i]);
    }
    if (error == 0 && cd_add_pwd(mysh) == 0)
        return;
    my_putstr("bash: cd: ");
    my_putstr(f);
    my_putstr(": No such file or directory\n");
}
