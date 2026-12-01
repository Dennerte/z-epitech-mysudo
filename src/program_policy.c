/*
** EPITECH PROJECT, 2025
** program_policy.c
** File description:
** Sudoers policy checking
*/

#include "my.h"

/*
** Checks if username is in the members string.
** returns 1 if found, 0 otherwise.
*/
static int check_members(char *username, char *members)
{
    if (members && strstr(members, username))
        return 1;
    return 0;
}

/*
** Checks if user belongs to a group.
** returns 1 if user is in group, 0 otherwise.
*/
static int user_in_group(char *username, char *groupname)
{
    FILE *fp = fopen("/etc/group", "r");
    char line[2000];
    char *token;
    char *members;

    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, ":");
        if (!token || strcmp(token, groupname) != 0)
            continue;
        strtok(NULL, ":");
        strtok(NULL, ":");
        members = strtok(NULL, ":\n");
        fclose(fp);
        return check_members(username, members);
    }
    fclose(fp);
    return 0;
}

/*
** Checks if user is authorized in sudoers file.
** returns 1 if authorized, 0 otherwise.
*/
static int check_sudoers_line(char *line, options_t *opts)
{
    char *token = strtok(line, " \t");
    char uid_str[32];
    __uid_t uid = getuid();

    if (!token)
        return 0;
    snprintf(uid_str, sizeof(uid_str), "%d", uid);
    if (token[0] == '#' && strcmp(token + 1, uid_str) == 0)
        return 1;
    if (strcmp(token, opts->invoking_user) == 0)
        return 1;
    if (token[0] == '%' && user_in_group(opts->invoking_user, token + 1))
        return 1;
    return 0;
}

/*
** Reads and checks sudoers policy.
** returns 0 if authorized, 84 if not authorized.
*/
int check_sudoers_policy(options_t *opts)
{
    FILE *fp = fopen("/etc/sudoers", "r");
    char line[2000];

    if (!fp) {
        write(2, "Failed to open sudoers file\n", 28);
        return 84;
    }
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#' || line[0] == '\n')
            continue;
        if (check_sudoers_line(line, opts)) {
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    write(2, "User not authorized in sudoers\n", 31);
    return 84;
}
