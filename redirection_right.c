/*
** EPITECH PROJECT, 2022
** REDIRECTION RIGHT
** File description:
** REDIRECTION RIGHT
*/
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void redirection_right(char *str1, char *str2, char **argv, char **env)
{
    pid_t pid = fork();
    while (pid == -1) {
        pid = fork();
    }

    int fd = 0;
    dup2(0, 0);
    fd = open(str2, O_CREAT | O_RDWR, 0664);
    dup2(fd, STDOUT_FILENO);
    close(fd);

    //char path[] = "/usr/bin/";
    char path[] = "serge.txt/";
    char **command = malloc(sizeof(char *) * 3);
    command[0] = malloc(sizeof(char) * 3);
    command[0][0] = 'l';
    command[0][1] = 's';
    command[0][2] = '\0';
    command[1] = malloc(sizeof(char) * 3);
    command[1][0] = 'l';
    command[1][1] = 's';
    command[1][2] = '\0';
    command[2] = NULL;
    execve(path, command, env);
    //int i = 0;
    //while (env[i] != NULL)
    //    printf("%s\n", env[i++]);
    /*FILE *fichier = fopen("./our", "w");
    int fd3 = open("./our", O_WRONLY);
    write(fd3, path, strlen(path));
    int i = 0;
    while (command[i] != NULL) {
        write(fd3, command[i], strlen(command[i]));
        i++;
    }*/
}

int main(int argc, char **argv, char **env)
{
    char str1[] = "ls";
    char str2[] = "serge.txt";

    redirection_right(str1, str2, argv, env);
    return 0;
}
