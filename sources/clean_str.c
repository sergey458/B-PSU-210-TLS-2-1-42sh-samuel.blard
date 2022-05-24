/*
** EPITECH PROJECT, 2022
** clear str
** File description:
** 42sh
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "project.h"
#include "libmy.h"

// @brief Fonction that take a string and remove unecessary space and \n
// @param str the string to clear
// @return the string without unecessary space and \n
char *clean_str(char *str)
{
    int j = 0;
    int last_is_space = 0;
    char *new_str = NULL;

    new_str = malloc(sizeof(char) * (my_strlen(str) + 1));
    if (new_str == NULL)
        return (NULL);
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\n') {
            new_str[j] = str[i];
            j++;
        }
        else if (str[i] == ' ' && last_is_space == 0) {
            new_str[j] = str[i];
            j++;
        }
        else last_is_space = 1;
    }
    new_str[j] = '\0';
    return (new_str);
}
