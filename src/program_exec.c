/*
** EPITECH PROJECT, 2025
** program_exec.c
** File description:
** .
*/

#include "my.h"

/*
** Retrieves the UID for a given username from /etc/passwd.
** returns UID on success, 0 on failure.
*/
static uid_t get_uid_from_user(char *user)
{
    FILE *fp = fopen("/etc/passwd", "r");
    char line[2000];
    char *token;
    uid_t uid;

    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (token && strcmp(token, user) == 0) {
            strtok(NULL, ":");
            token = strtok(NULL, ":");
            uid = atoi(token);
            fclose(fp);
            return uid;
        }
    }
    fclose(fp);
    return 0;
}

/*
** Retrieves the GID for a given group name from /etc/group.
** returns GID on success, 0 on failure.
*/
static gid_t get_gid_from_group(char *group)
{
    FILE *fp = fopen("/etc/group", "r");
    char line[2000];
    char *token;
    gid_t gid;

    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (token && strcmp(token, group) == 0) {
            strtok(NULL, ":");
            token = strtok(NULL, ":");
            gid = atoi(token);
            fclose(fp);
            return gid;
        }
    }
    fclose(fp);
    return 0;
}

/*
** Executes a command with the specified options.
** returns nothing.
*/
void exec_function(options_t *opts, int cmd_start_index)
{
    uid_t target_uid = 0;
    gid_t target_gid = 0;

    if (opts->target_user)
        target_uid = get_uid_from_user(opts->target_user);
    else
        target_uid = 0;
    if (opts->target_group)
        target_gid = get_gid_from_group(opts->target_group);
    else
        target_gid = 0;
    if (setgid(target_gid) != 0)
        target_gid = 0;
    if (setuid(target_uid) != 0)
        target_uid = 0;
    execvp(opts->cmd_argv[cmd_start_index],
        &opts->cmd_argv[cmd_start_index]);
    write(2, "Command execution failed\n", 25);
    exit(84);
}
