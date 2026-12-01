/*
** EPITECH PROJECT, 2025
** program_auth.c
** File description:
** All the authentication functions for the my_sudo
*/

#include "my.h"

/*
** Checks if the UID matches the file UID from /etc/passwd.
** returns 1 if match, 0 otherwise.
*/
static int check_uid_match(__uid_t uid, char *token, char *username)
{
    __uid_t file_uid;

    if (!token)
        return 0;
    file_uid = atoi(token);
    if (file_uid != uid)
        return 0;
    return 1;
}

/*
** Gets the username associated with a given UID.
** returns username string on success, NULL on failure.
*/
static char *get_username_from_uid(__uid_t uid)
{
    FILE *fp = fopen("/etc/passwd", "r");
    char line[2000];
    char *username = NULL;
    char *token;

    if (!fp)
        return NULL;
    while (fgets(line, sizeof(line), fp)) {
        username = strtok(line, ":");
        strtok(NULL, ":");
        token = strtok(NULL, ":");
        if (check_uid_match(uid, token, username)) {
            username = strdup(username);
            fclose(fp);
            return username;
        }
    }
    fclose(fp);
    return NULL;
}

/*
** Checks if a user exists in /etc/passwd.
** returns 1 if user exists, 0 otherwise.
*/
static int user_exists(const char *username)
{
    FILE *fp = fopen("/etc/passwd", "r");
    char line[2000];
    char *token;

    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (token && strcmp(token, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/*
** Checks if a group exists in /etc/group.
** returns 1 if group exists, 0 otherwise.
*/
static int group_exists(const char *groupname)
{
    FILE *fp = fopen("/etc/group", "r");
    char line[1024];
    char *token;

    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (token && strcmp(token, groupname) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/*
** Validates the invoking user and target user.
** returns 0 on success, 84 on failure.
*/
int check_user(options_t *opts)
{
    __uid_t uid = getuid();
    char *username = get_username_from_uid(uid);

    if (username == NULL) {
        fprintf(stderr, "Failed to get current user\n");
        return 84;
    }
    opts->invoking_user = username;
    if (opts->target_user != NULL) {
        if (!user_exists(opts->target_user)) {
            fprintf(stderr, "Unknown user: %s\n", opts->target_user);
            return 84;
        }
    }
    if (check_password(opts) != 0)
        return 84;
    return 0;
}

/*
** Validates the target group if specified.
** returns 0 on success, 84 on failure.
*/
int check_group(options_t *opts)
{
    if (opts->target_group == NULL)
        return 0;
    if (!group_exists(opts->target_group)) {
        fprintf(stderr, "Unknown group: %s\n", opts->target_group);
        return 84;
    }
    return 0;
}
