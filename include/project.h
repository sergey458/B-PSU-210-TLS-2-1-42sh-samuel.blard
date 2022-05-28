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
        char *old_pwd;
    } minishell_t;

    typedef struct args_splitter_s {
        char **comment;
        int *index_comment;
        int number_of_comment;
    } args_splitter_t;

    //@brief struct
    // @param args The differents args splited
    // @param action_to_do The differents action to do
    // @param number_of_action used in the making not usable after
    typedef struct args_separator_s {
        char **args;
        char **action_to_do;
        int number_of_args;
    } args_separator_t;

int is_builtin(minishell_t *mysh, char *fonc, char *arg, char *cmd);
void init_struct(minishell_t *mysh_struct, char **env);
void disp_env(minishell_t *mysh);
void set_env(minishell_t *mysh, char *str);
void del_env(minishell_t *mysh, char *str);
char *get_data(char *str);
char *get_name(char *str);
char **get_path(char **env);
void do_cd(minishell_t *mysh, char *fonc);
char **transform_list_array(minishell_t *mysh);
args_separator_t get_each_command(char *str);
char **init_separators(void);
void clean_commands(args_separator_t *argt);
void conditions(minishell_t *mysh, char **cmd, char **condition);
int exec_pipe(minishell_t *mysh, char **cmd);
int execute_command(minishell_t *mysh, char **array);
int exec_pipe(minishell_t *mysh, char **cmd);

#endif
