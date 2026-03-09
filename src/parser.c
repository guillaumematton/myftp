/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** parser
*/

#include "server.h"

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

bool is_number(const char *str)
{
    for (int i = 0; str[i]; i++) {
        if (!is_digit(str[i])) {
            return false;
        }
    }
    return true;
}

bool is_directory(const char *path)
{
    struct stat st;

    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
        return true;
    return false;
}

char *get_data_path(char **argv)
{
    if (argv[2] == NULL)
        return NULL;
    if (!is_directory(argv[2]))
        return NULL;
    return argv[2];
}

int read_arg1(char **args)
{
    int port = 0;

    if (args[1] == NULL) {
        return 8080;
    }
    if (!is_number(args[1])) {
        fprintf(stderr, "Port argument must be a number\n");
        return -1;
    }
    port = atoi(args[1]);
    if (port > 65535 || port < 1024) {
        fprintf(stderr, "Port must be between 1024 and 65535\n");
        return -1;
    }
    return port;
}
