/*
** EPITECH PROJECT, 2022
** Lib
** File description:
** All the strcopy
*/

#include <stdio.h>
#include <stdlib.h>
#include "libmy.h"

// @brief Copy a string
// @param str the string to copy
// @return the copy of the string
char *my_strcopy(char *str)
{
    char *copy = NULL;
    int i = 0;

    if (str == NULL)
        return (NULL);
    copy = malloc(sizeof(char) * (my_strlen(str) + 1));
    if (copy == NULL)
        return (NULL);
    for (i = 0; str[i] != '\0'; i++)
        copy[i] = str[i];
    copy[i] = '\0';
    return (copy);
}

// @brief Copy a string from an index
// @param str the string to copy
// @param index the index to start the copy
// @return the copy of the string
char *my_strcopy_fi(char *str, int i)
{
    char *copy = NULL;
    int j = 0;

    if (str == NULL)
        return (NULL);
    copy = malloc(sizeof(char) * (my_strlen(str) + 1));
    if (copy == NULL)
        return (NULL);
    for (j = 0; str[i] != '\0'; i++, j++)
        copy[j] = str[i];
    copy[j] = '\0';
    return (copy);
}

// @brief Copy a string until an index
// @param str the string to copy
// @param index the index to stop the copy
// @return the copy of the string
char *my_strcopy_ti(char *str, int i)
{
    char *copy = NULL;
    int j = 0;

    if (str == NULL)
        return (NULL);
    copy = malloc(sizeof(char) * (i + 1));
    if (copy == NULL)
        return (NULL);
    for (j = 0; j < i; j++)
        copy[j] = str[j];
    copy[j] = '\0';
    return (copy);
}

// @brief Copy a string from an index until an other index
// @param str the string to copy
// @param index the index to start the copy
// @param index2 the index to stop the copy
// @return the copy of the string
char *my_strcopy_fi_tj(char *str, int i, int j)
{
    char *copy = NULL;
    int k = 0;

    if (str == NULL)
        return (NULL);
    copy = malloc(sizeof(char) * (j - i + 1));
    if (copy == NULL)
        return (NULL);
    for (k = 0; i < j; i++, k++)
        copy[k] = str[i];
    copy[k] = '\0';
    return (copy);
}
