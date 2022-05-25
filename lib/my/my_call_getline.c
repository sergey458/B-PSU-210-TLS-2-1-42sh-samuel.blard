/*
** EPITECH PROJECT, 2022
** Lib
** File description:
** My_call_getline
*/

#include <stdio.h>

// @brief Call the getline fonction
// @param the pointer to the string that shall equal getline
// @return put the result of getline in the given argument
void call_getline(char **str)
{
    char *line = NULL;
    size_t len = 0;

    getline(&line, &len, stdin);
    *str = line;
}
