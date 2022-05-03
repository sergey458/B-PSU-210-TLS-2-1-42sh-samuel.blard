/*
** EPITECH PROJECT, 2022
** my_concat
** File description:
** make one string from two
*/

#include <stdlib.h>
#include "libmy.h"

// @brief make one string from two
// @param first string to concat
// @param second string to concat
// @return The result of the concat
char *my_concat(char *first, char *second)
{
    char *str;
    int lenght = 0;
    int index = 0;

    lenght = my_strlen(first) + my_strlen(second);
    str = malloc(sizeof(char) * lenght + 1);
    for (; first[index] != '\0'; index++)
        str[index] = first[index];
    for (int cnt = 0; second[cnt] != '\0'; cnt++, index++)
        str[index] = second[cnt];
    str[index] = '\0';
    return (str);
}

// @brief make one string from two and add a / in beetween
// @param first string to concat
// @param second string to concat
// @return The result of the concat
char *my_concat_dir(char *first, char *second)
{
    char *str;
    int lenght = 0;
    int index = 0;

    lenght = my_strlen(first) + my_strlen(second);
    str = malloc(sizeof(char) * lenght + 2);
    for (; first[index] != '\0'; index++)
        str[index] = first[index];
    str[index] = '/';
    index++;
    for (int cnt = 0; second[cnt] != '\0'; cnt++, index++)
        str[index] = second[cnt];
    str[index] = '\0';
    return (str);
}
