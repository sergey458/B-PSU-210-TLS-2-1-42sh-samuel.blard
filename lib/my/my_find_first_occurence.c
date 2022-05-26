/*
** EPITECH PROJECT, 2022
** Lib
** File description:
** Find the index of a specified char in a string
*/

// @brief Find the first occurence of a char in a string
// @param The string to find the char from
// @param The char to find in the string
// @return the index of the char or -1
int my_find_first_occurence(char *str, char c)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == c)
            return (i);
        i++;
    }
    return (-1);
}

// @brief Find the second occurence of a char in a string
// @param The string to find the char from
// @param The char to find in the string
// @return the index of the char or -1
int my_find_x_occurence(char *str, char c, int x)
{
    int i = 0;
    int nb = 0;

    while (str[i] != '\0') {
        if (str[i] == c) {
            nb++;
        }
        if (nb == x) {
            return (i);
        }
        i++;
    }
    return (-1);
}
