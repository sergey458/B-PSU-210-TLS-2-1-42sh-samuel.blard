/*
** EPITECH PROJECT, 2021
** my_strlen
** File description:
** my_strlen
*/

// @brief function that return the length of a string
// @param str the string to count
// @return the lenght of the string
int my_strlen(char const *str)
{
    int cnt = 0;

    while (str[cnt] != '\0')
        cnt++;
    return (cnt);
}
