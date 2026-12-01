/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef MY_H
    #define MY_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>

typedef struct options_s {
    char *target_user;
    char *target_group;
    char **cmd_argv;
    char *invoking_user;
    char *invoking_passwd;
} options_t;

int check_user(options_t *opts);
int check_group(options_t *opts);
int check_user(options_t *opts);
void exec_function(options_t *opts, int cmd_start_index);
int check_password(options_t *opts);
int check_sudoers_policy(options_t *opts);

#endif
