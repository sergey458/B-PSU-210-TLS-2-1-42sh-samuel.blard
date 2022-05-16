/*
** EPITECH PROJECT, 2022
** Minishell2
** File description:
** Initialise everything
*/

#include <stdio.h>
#include <stdlib.h>
#include "project.h"
#include "libmy.h"

// @brief display the whole environment
// @param mysh the shell struct
void disp_env(minishell_t *mysh)
{
    env_t *temp = NULL;

    temp = mysh->environment;
    while (temp->next != NULL) {
        my_putstr(temp->name);
        my_putchar('=');
        my_putstr(temp->data);
        my_putchar('\n');
        temp = temp->next;
    }
    my_putstr(temp->name);
    my_putchar('=');
    my_putstr(temp->data);
    my_putchar('\n');
}

// @brief add a env_t to the environment from a string
// @param mysh the struct from the shell
// @param str the string to add
void set_env(minishell_t *mysh, char *str)
{
    env_t *temp = NULL;
    char **array = NULL;
    int stop = 0;

    array = my_str_to_word_array(str, ' ');
    if (str_count(array) != 2) {
        my_putstr("setenv: Wrong number of arguments.\n");
        return;
    }
    temp = mysh->environment;
    for (; temp->next != NULL && stop == 0;) {
        if (my_strcmp(temp->next->name, array[0]) == 0)
            stop = 1;
        else
            temp = temp->next;
    }
    if (stop == 0)
        temp->next = malloc(sizeof(env_t));
    temp->next->name = array[0];
    temp->next->data = array[1];
}

// @brief //RETURN INSTANT//remove a env_t from the environment from a string
// @param mysh the struct from the shell
// @param str the string to remove from
void del_env(minishell_t *mysh, char *str)
{
    env_t *temp = NULL;
    char **array = NULL;

    array = my_str_to_word_array(str, ' ');
    if (str == NULL || my_strlen(str) == 0 || str_count(array) != 1) {
        my_putstr("delenv: Wrong number of arguments.\n");
        return;
    }
    temp = mysh->environment;
    while (temp->next->next != NULL && my_strcmp(temp->next->name, str) != 0) {
        temp = temp->next;
    }
    if (temp->next->next == NULL && my_strcmp(temp->next->name, str)) {
        my_putstr("Could not find the env\n");
        return;
    }
    if (temp->next->next != NULL)
        temp->next = temp->next->next;
    else
        temp->next = NULL;
}

char **transform_list_array(minishell_t *mysh)
{
    env_t *temp = NULL;
    char **array = NULL;
    int cnt = 0;
    int y = 0;

    temp = mysh->environment;
    while (temp->next != NULL) {
        cnt++;
        temp = temp->next;
    }
    cnt++;
    array = malloc(sizeof(char *) * cnt);
    temp = mysh->environment;
    for (int i = 0; i < cnt; i++) {
        array[i] = my_concat(temp->name, my_concat("=", temp->data));
        array[i + 1] = NULL;
        temp = temp->next;
    }
    return array;
}
