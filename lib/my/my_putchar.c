/*
** EPITECH PROJECT, 2021
** my_putchar
** File description:
** my_putchar
*/

#include <unistd.h>

// @brief function that print a char
// @param c the char to print
void my_putchar(char c)
{
    write(1, &c, 1);
}
