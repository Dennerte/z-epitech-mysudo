/*
** EPITECH PROJECT, 2025
** program_passwd.c
** File description:
** .
*/

#include "my.h"

/*
** Prompts the user to enter their password.
** returns password string.
*/
static char *enter_password(char *username)
{
    char *password = malloc(256);

    printf("[my_sudo] password for %s: ", username);
    scanf("%s", password);
    return password;
}

/*
** Compares input password with stored password.
** returns 1 if match, 0 otherwise.
*/
static int compare_password(char *input_password, char *stored_password)
{
    if (strcmp(input_password, stored_password) == 0)
        return 1;
    return 0;
}

/*
** Creates a hash of the password using the token (salt).
** returns 1 on success, 0 on failure.
*/
static int make_hash(char *password, char *token)
{
    char *hashed;

    hashed = crypt(password, token);
    if (hashed == NULL)
        return 0;
    return 1;
}

/*
** Helper function to parse shadow file and extract password hash.
** returns nothing.
*/
static void get_stored_password_helper(char *line,
    char *username,
    char **stored_hash)
{
    char *token;

    token = strtok(line, ":");
    if (token && strcmp(token, username) == 0) {
        *stored_hash = strtok(NULL, ":");
        if (*stored_hash && strcmp(*stored_hash, "x") != 0)
            *stored_hash = strdup(*stored_hash);
        else
            *stored_hash = NULL;
    }
}

/*
** Retrieves the password hash from /etc/shadow for a user.
** returns password hash string on success, NULL on failure.
*/
static char *get_stored_password(char *username)
{
    FILE *fp = fopen("/etc/shadow", "r");
    char line[2000];
    char *stored_hash = NULL;

    if (!fp)
        return NULL;
    while (fgets(line, sizeof(line), fp)) {
        get_stored_password_helper(line, username, &stored_hash);
        if (stored_hash != NULL) {
            fclose(fp);
            return stored_hash;
        }
    }
    fclose(fp);
    return NULL;
}

/*
** Helper function to verify password match and handle attempt counting.
** returns 0 on success, 84 on failure.
*/
static int check_password_helper(char *stored_hash,
    char *hashed,
    int *attempts)
{
    if (!hashed) {
        write(2, "Crypt failed\n", 13);
        (*attempts)++;
        if (*attempts < 3)
            write(2, "Sorry, try again.\n", 18);
    }
    if (compare_password(hashed, stored_hash))
        return 0;
    (*attempts)++;
    if (*attempts < 3)
        write(2, "Sorry, try again.\n", 18);
    return 84;
}

/*
** Authenticates user with password from stdin, allowing 3 attempts.
** returns 0 on success, 84 on failure.
*/
int check_password(options_t *opts)
{
    char *stored_hash;
    char *hashed;
    int attempts = 0;

    if (getuid() == 0)
        return 0;
    stored_hash = get_stored_password(opts->invoking_user);
    if (!stored_hash)
        return 0;
    while (attempts < 3) {
        opts->invoking_passwd = enter_password(opts->invoking_user);
        hashed = crypt(opts->invoking_passwd, stored_hash);
        check_password_helper(stored_hash, hashed, &attempts);
        free(opts->invoking_passwd);
        if (attempts < 3 && compare_password(hashed, stored_hash))
            return 0;
    }
    free(stored_hash);
    return 84;
}
