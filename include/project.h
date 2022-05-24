/*
** EPITECH PROJECT, 2021
** minishell2
** File description:
** minishell2
*/

#ifndef HEADER_MINISHELL2_
    #define HEADER_MINISHELL2_
    typedef struct env_s{
        char *name;
        char *data;
        struct env_s *next;
    } env_t;

    typedef struct minishell_s{
        int exit;
        env_t *environment;
        char **path;
        char *pwd;
        char *new_pwd;
    } minishell_t;

int is_builtin(minishell_t *mysh, char *fonc, char *arg);
void init_struct(minishell_t *mysh_struct, char **env);
void disp_env(minishell_t *mysh);
void set_env(minishell_t *mysh, char *str);
void del_env(minishell_t *mysh, char *str);
char *get_data(char *str);
char *get_name(char *str);
char **get_path(char **env);
void do_cd(minishell_t *mysh, char *fonc);
char **transform_list_array(minishell_t *mysh);
char *clean_str(char *str);

#endif
