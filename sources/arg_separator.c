/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** Separate the given string into different part
*/

#include <stdio.h>
#include <stdlib.h>
#include "libmy.h"
#include "project.h"

// @brief find if the separator is in the string
// @param str the string to check
// @param separator the separator to find
// @return the index of the separator in the string or -1 if not found
int is_it_separator(char *str, char **separators)
{
    for (int i = 0; separators[i] != NULL; i++) {
        if (my_strcmp_i(str, separators[i], my_strlen(separators[i])) == 0)
            return (i);
    }
    return (-1);
}

// @brief Return the number of separators in the string
// @param str The string to check
// @param separators The separators to check
// @return The number of separators in the string
int get_number_of_separators(char *str, char **separators)
{
    int nb_separators = 0;
    int sep_i = 0;

    for (int cnt = 0; str[cnt] != '\0'; cnt++) {
        if ((sep_i = is_it_separator(str + cnt, separators)) != -1) {
            nb_separators++;
            cnt = cnt - 1 + my_strlen(separators[sep_i]);
        }
    }
    return (nb_separators);
}

// @brieff find all the separator in the string
// @param str The string to check
// @param separators The separators to check
// @param args The args_separator_t struct to fill
// @return Nothing: the args_separator_t struct is filled
void get_separator(char *str, char **sep, args_separator_t *args)
{
    int sep_i = 0;
    int sep_nb = 0;

    for (int cnt = 0; str[cnt] != '\0'; cnt++) {
        if ((sep_i = is_it_separator(str + cnt, sep)) != -1) {
            cnt = cnt - 1 + my_strlen(sep[sep_i]);
            args->action_to_do[sep_nb] = my_strcopy(sep[sep_i]);
            sep_nb++;
        }
    }
    args->action_to_do[sep_nb] = NULL;
    return;
}

//@brief take the commands from the string and put them in an array
//@param str The string to split
//@param args The struct to fill
//@return Nothing: the struct is filled
void get_commands(char *str, args_separator_t *args)
{
    char **temp_array = NULL;
    char *temp_str = NULL;

    temp_str = my_strcopy(str);
    for (int cnt = 0; cnt < args->number_of_args; cnt++) {
        temp_array = my_str_split(temp_str, args->action_to_do[cnt][0]);
        args->args[cnt] = my_strcopy(temp_array[0]);
        temp_str = my_strcopy(temp_array[1] +
        (my_strlen(args->action_to_do[cnt]) - 1));
        free(temp_array[0]);
        if (cnt + 1 < args->number_of_args)
            free(temp_array[1]);
        else {
            args->args[cnt + 1] = my_strcopy(temp_array[1] +
            (my_strlen(args->action_to_do[cnt]) - 1));
            args->args[cnt + 2] = NULL;
            free(temp_array[1]);
        }
    }
    free(temp_str);
    free(temp_array);
}

// @brief This function split the string in commands and separators
// @param str The string to split
// @return The args_separator_t struct filled with the commands and separators
args_separator_t get_each_command(char *str)
{
    args_separator_t args = {NULL, NULL, 0};
    char **separators = NULL;
    char **temp = NULL;
    int nb_of_separators = 0;

    separators = init_separators();
    nb_of_separators = get_number_of_separators(str, separators);
    args.args = malloc(sizeof(char *) * (nb_of_separators + 2));
    args.action_to_do = malloc(sizeof(char *) * (nb_of_separators + 1));
    get_separator(str, separators, &args);
    args.number_of_args = nb_of_separators;
    get_commands(str, &args);
    clean_commands(&args);
    return (args);
}
