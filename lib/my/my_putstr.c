/*
** EPITECH PROJECT, 2021
** my_putstr
** File description:
** my_putstr
*/

#include "libmy.h"
#include <unistd.h>

// @brief function that print a string
// @param str the string to print
void my_putstr(char *str)
{
    write (1, str, my_strlen(str));
}
