/*
** EPITECH PROJECT, 2025
** MY_SUDO
** File description:
** Main entry point for mysudo
*/

#include "my.h"

/*
** Prints the usage information for the program.
** returns nothing.
*/
static void print_usage(void)
{
    printf("usage: my_sudo [-ug] command [args ...]\n");
}

/*
** Prints the help information for the program.
** returns nothing.
*/
static void print_h(void)
{
    printf("usage: ./my_sudo -h\n");
    printf("usage: my_sudo [-ug] [command [args ...]]\n");
}

/*
** Handles the '-u' option.
** returns 0 on success, 84 on failure.
*/
static int handle_u_option(int argc, char **argv, int *i, options_t *opts)
{
    *i += 1;
    if (*i >= argc) {
        write(2, "Invalid option\n", 15);
        return 84;
    }
    opts->target_user = argv[*i];
    *i += 1;
    return 0;
}

/*
** Handles the '-g' option.
** returns 0 on success, 84 on failure.
*/
static int handle_g_option(int argc, char **argv, int *i, options_t *opts)
{
    *i += 1;
    if (*i >= argc) {
        write(2, "Invalid option\n", 15);
        return 84;
    }
    opts->target_group = argv[*i];
    *i += 1;
    return 0;
}

/*
** Checks and processes command-line parameters.
** returns 0 on success, exits with 84 on failure.
*/
static int check_params(int argc, char **argv, int *i, options_t *opts)
{
    if (strcmp(argv[*i], "-h") == 0) {
        print_h();
        exit(0);
    }
    if (strcmp(argv[*i], "-u") == 0)
        return handle_u_option(argc, argv, i, opts);
    if (strcmp(argv[*i], "-g") == 0)
        return handle_g_option(argc, argv, i, opts);
    write(2, "Invalid option\n", 15);
    exit(84);
}

/*
** Parses command-line options.
** returns 0 on success, 84 on failure.
*/
static int parse_options(int argc, char **argv, options_t *opts, int *i)
{
    int check = 0;

    while (*i < argc && argv[*i][0] == '-') {
        check = check_params(argc, argv, i, opts);
        if (check != 0)
            return check;
    }
    return 0;
}

/*
** Validates user and group checks.
** returns 0 on success, 84 on failure.
*/
static int validate_checks(options_t *opts)
{
    int check = check_user(opts);

    if (check != 0)
        return check;
    check = check_group(opts);
    return check;
}

/*
** Main entry point of the application.
** returns 0 on success, 84 on failure.
*/
int main(int argc, char **argv)
{
    options_t opts = {.target_user = NULL, .target_group = NULL,
        .cmd_argv = argv, .invoking_user = NULL};
    int i = 1;

    if (argc < 2) {
        printf("No arguments provided.\n");
        return 84;
    }
    if (parse_options(argc, argv, &opts, &i) != 0 || i >= argc) {
        if (i >= argc)
            write(2, "No command provided.\n", 21);
        return 84;
    }
    if (validate_checks(&opts) != 0)
        return 84;
    if (check_sudoers_policy(&opts) != 0)
        return 84;
    exec_function(&opts, i);
    return 0;
}
