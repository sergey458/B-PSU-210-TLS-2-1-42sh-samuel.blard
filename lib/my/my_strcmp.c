/*
** EPITECH PROJECT, 2022
** my_strcmp
** File description:
** Compare two string
*/

#include <stdio.h>
#include "libmy.h"

// @brief Compare two string
// @param First string to compare
// @param second string to compare
// @return The result of the comparison 0 == same\ 1 == different
int my_strcmp(char *first, char *second)
{
    if (first == NULL || second == NULL)
        return (84);
    if (my_strlen(first) != my_strlen(second))
        return (84);
    for (int cnt = 0; first[cnt] != '\0'; cnt++) {
        if (first[cnt] != second[cnt])
            return (84);
    }
    return (0);
}

// @brief Compare the i first number of char of two string
// @param First string to compare
// @param second string to compare
// @param The number of char to compare
// @return The result of the comparison
int my_strcmp_i(char *first, char *second, int i)
{
    if (my_strlen(first) < i || my_strlen(second) < i)
        return (84);
    for (int cnt = 0; cnt < i; cnt++) {
        if (first[cnt] != second[cnt])
            return (84);
    }
    return (0);
}
