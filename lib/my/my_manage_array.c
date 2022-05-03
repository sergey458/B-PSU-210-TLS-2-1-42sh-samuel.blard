/*
** EPITECH PROJECT, 2022
** Lib
** File description:
** My_str_to_word_array, str_count, str_split
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libmy.h"

// @brief number of specific char in a string
// @param str the string to count
// @param c the char to count
// @return the number of specific char in a string
int char_count(char *str, char c)
{
    int cnt = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == c)
            cnt++;
    }
    return (cnt);
}

// @brief function that return the number of string in an array
// @param str the array to count
// @return the number of string in the array
int str_count(char **str)
{
    int cnt = 0;

    for (int i = 0; str[i] != NULL; i++)
        cnt++;
    return (cnt);
}
/**
* @brief transform a string into an array using a delimiter using strtok
* @param str the string to transform
* @param delim the delimiting character
* @return the array of string
*/
char **my_str_to_word_array(char *str, char delim)
{
    char **array = NULL;
    char *tmp = NULL;
    int cnt = 0;

    if (str == NULL)
        return (NULL);
    array = malloc(sizeof(char *) * (char_count(str, delim) + 2));
    if (array == NULL)
        return (NULL);
    tmp = strtok(str, &delim);
    while (tmp != NULL) {
        array[cnt] = my_strcopy(tmp);
        tmp = strtok(NULL, &delim);
        cnt++;
    }
    array[cnt] = NULL;
    return (array);
}

// @brief transform a string into an array of two string using a delimiter
// @param str the string to transform
// @param delim the delimiting character
// @return the array of string
char **my_str_split(char *str, char delim)
{
    char **array = NULL;

    if (str == NULL)
        return (NULL);
    array = malloc(sizeof(char *) * 3);
    if (array == NULL)
        return (NULL);
    array[0] = malloc(sizeof(char) * (my_strlen(str) + 1));
    array[1] = malloc(sizeof(char) * (my_strlen(str) + 1));
    for (int cnt = 0, x = 0, y = 0; str[cnt] != '\0'; cnt++) {
        if (str[cnt] == delim && x == 0) {
            x++;
            y = 0;
        } else {
            array[x][y] = str[cnt];
            y++;
        }
    }
    return (array);
}

char **copy_array_left(char **array, int nb)
{
    char **new_array = NULL;

    new_array = malloc(sizeof(char *) * (str_count(array) - nb));
    for (int cnt = nb; array[cnt] != NULL; cnt++) {
        new_array[cnt - nb] = my_strcopy(array[cnt]);
    }
    return (new_array);
}
