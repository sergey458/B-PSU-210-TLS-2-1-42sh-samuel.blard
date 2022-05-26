/*
** EPITECH PROJECT, 2022
** Lib
** File description:
** My str clean
*/

#include <stdio.h>
#include <stdlib.h>
#include "libmy.h"

// @brief Remove the space at the beginning and when there is 
//more than one in a row
// @param str The string to clean
// @return the string cleaned
char *clean_str(char *str)
{
    int i = 0;
    int j = 0;
    char *new_str = malloc(sizeof(char) * (my_strlen(str) + 1));

    while (str[i] == ' ')
        i++;
    while (str[i] != '\0') {
        new_str[j] = str[i];
        i++;
        j++;
        while (str[i] == ' ' && str[i - 1] == ' ')
            i++;
    }
    if (new_str[j - 1] == ' ')
        j--;
    new_str[j] = '\0';
    free(str);
    return (new_str);
}
