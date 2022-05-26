/*
** EPITECH PROJECT, 2021
** librairie
** File description:
** La librairie
*/

#ifndef libmy_h
    #define libmy_h
    typedef struct args_splitter_s {
        char **comment;
        int *index_comment;
        int number_of_comment;
    } args_splitter_t;
    typedef struct args_separator_s {
        char **args;
        char **action_to_do;
        int number_of_args;
    } args_separator_t;

char *my_concat(char *first, char *second);
char *my_concat_dir(char *first, char *second);
int my_find_first_occurence(char *str, char c);
int str_count(char **str);
char **my_str_to_word_array(char *, char);
char **my_str_split(char *str, char delim);
void my_put_nbr(int nb);
void my_putchar(char c);
void my_putstr(char *str);
int my_strcmp(char *, char *);
int my_strcmp_i(char *first, char *second, int i);
char *my_strcopy(char *str);
char *my_strcopy_fi(char *str, int i);
char *my_strcopy_ti(char *str, int i);
char *my_strcopy_fi_tj(char *str, int i, int j);
int my_strlen(char *str);

#endif
