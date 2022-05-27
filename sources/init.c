/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** init
*/

#include <stdio.h>
#include <stdlib.h>
#include "project.h"
#include "libmy.h"

// @brief get the name of the string
// @param str the string to get the name from
// @return the malloc'ed name string
char *get_name(char *str)
{
    char *name = NULL;
    int size = 0;

    for (int cnt = 0; str[cnt] != '\0' && str[cnt] != '='; cnt++, size++);
    name = malloc(sizeof(char) * (size + 1));
    for (int cnt = 0; cnt < size; cnt++)
        name[cnt] = str[cnt];
    name[size] = '\0';
    return (name);
}

// @brief get the data of the string
// @param str the string to get the data from
// @return the malloc'ed data string
char *get_data(char *str)
{
    char *data = NULL;
    int lenght = 0;

    lenght = my_strlen(str);
    data = malloc(sizeof(char) * (lenght + 1));
    for (int cnt = 0, egal_fnd = 0, i = 0; str[cnt] != '\0'; cnt++) {
        if (egal_fnd == 1) {
            data[i] = str[cnt];
            i++;
        } else if (egal_fnd == 0 && str[cnt] == '=')
            egal_fnd = 1;
    }
    data[lenght] = '\0';
    return (data);
}

// @brief set the environment
// @param mysh, the minishell
// @param name the name of the variable
// @param data the data of the variable
void static init_set_env(minishell_t *mysh, char *name, char *data)
{
    env_t *temp = NULL;
    env_t *new = malloc(sizeof(new));

    temp = mysh->environment;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new;
    new->data = data;
    new->name = name;
    if (my_strcmp(new->name, "PATH") == 0) {
        mysh->path = my_str_to_word_array(new->data, ':');
    }
    if (my_strcmp(new->name, "PWD") == 0) {
        mysh->pwd = my_strcopy(new->data);
        mysh->old_pwd = my_strcopy(new->data);
    }
    new->next = NULL;
}

// @brief initialise the struct
// @param mysh, the struct to initialise
// @param the environment
void init_struct(minishell_t *mysh_struct, char **env)
{
    env_t *envir;

    mysh_struct->path = NULL;
    envir = malloc(sizeof(*envir));
    mysh_struct->exit = 0;
    envir->next = NULL;
    envir->name = get_name(env[0]);
    envir->data = get_data(env[0]);
    mysh_struct->environment = envir;
    for (int cnt = 1; env[cnt]; cnt++)
        init_set_env(mysh_struct, get_name(env[cnt]), get_data(env[cnt]));
}
