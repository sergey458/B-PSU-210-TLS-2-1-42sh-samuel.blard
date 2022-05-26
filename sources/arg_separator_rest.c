/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** The rest of the arg handler
*/

#include <stdio.h>
#include <stdlib.h>
#include "libmy.h"
#include "project.h"

// @brief take the part of a string between two "
// @param str the string to take the part of
// @param the struct to fill with the index of the removed string
// @param the index of the comment removed
// @return the string between the two "
char *split_args(char *arg, args_splitter_t *arg_t, int occ)
{
    int temp1 = 0;
    int temp2 = 0;
    char *str = NULL;

    temp1 = my_find_x_occurence(arg, '"', 1 + (occ * 2));
    temp2 = my_find_x_occurence(arg, '"', 2 + (occ * 2));
    if (temp1 == -1 || temp2 == -1)
        return (NULL);
    arg_t->index_comment[occ] = temp1;
    str = my_strcopy_fi_tj(arg, temp1 + 1, temp2);
    return (str);
}

// @brief remove the part of a string between ""
// @param str the string to remove from
// @return the string without the part between ""
char *remove_comment(char *str)
{
    char *new_str = NULL;
    int inquote = 0;

    new_str = malloc(sizeof(char) * (my_strlen(str) + 1));
    if (new_str == NULL)
        return (NULL);
    for (int i = 0, j = 0; str[i] != '\0'; i++) {
        if (inquote == 0 && str[i] == '"') {
            inquote = 1;
        }
        else if (inquote == 1 && str[i] == '"') {
            inquote = 0;
        }
        if (inquote == 0 && str[i] != '"') {
            new_str[j] = str[i];
            j++;
        }
    }
    return (new_str);
}

// @brief function that add a '"' at the begginig and end of a string
// @param str the string to modify
// @return the modified string
char *in_comma(char *str)
{
    char *new_str = NULL;
    int cnt = 0;

    new_str = malloc(sizeof(char) * (my_strlen(str) + 3));
    new_str[0] = '"';
    for (; str[cnt] != '\0'; cnt++)
        new_str[1 + cnt] = str[cnt];
    cnt++;
    new_str[cnt] = '"';
    cnt++;
    new_str[cnt] = '\0';
    return (new_str);
}

// @brief initialise the array separators
// @param noparam:
// @return the array with the list of separators
char **init_separators(void)
{
    char **separators = NULL;

    separators = malloc(sizeof(char *) * 8);
    separators[0] = "&&";
    separators[1] = "||";
    separators[2] = ">>";
    separators[3] = "<<";
    separators[4] = "|";
    separators[5] = ">";
    separators[6] = "<";
    separators[7] = NULL;
    return (separators);
}

void clean_commands(args_separator_t *argt)
{
    for (int i = 0; argt->args[i] != NULL; i++) {
        argt->args[i] = clean_str(argt->args[i]);
    }
    return;
}
