/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** cmd
*/

#include "server.h"

bool use_file_action_commands(client_t *client, char *cmd, char *arg)
{
    if (strcmp(cmd, "DELE") == 0) {
        dele(client, arg);
        return true;
    }
    if (strcmp(cmd, "STOR") == 0) {
        stor(client, arg);
        return true;
    }
    if (strcmp(cmd, "RETR") == 0) {
        retr(client, arg);
        return true;
    }
    return false;
}

bool use_connection_commands(client_t *client, char *cmd, char *arg)
{
    if (strcmp(cmd, "PASV") == 0) {
        pasv(client, arg);
        return true;
    }
    if (strcmp(cmd, "PORT") == 0) {
        port(client, arg);
        return true;
    }
    if (strcmp(cmd, "LIST") == 0) {
        list(client, arg);
        return true;
    }
    if (use_file_action_commands(client, cmd, arg))
        return true;
    return false;
}

bool use_display_commands(client_t *client, char *cmd, char *arg)
{
    if (strcmp(cmd, "PWD") == 0) {
        pwd(client, arg);
        return true;
    }
    if (strcmp(cmd, "HELP") == 0) {
        help(client, arg);
        return true;
    }
    if (strcmp(cmd, "NOOP") == 0) {
        noop(client, arg);
        return true;
    }
    if (use_connection_commands(client, cmd, arg))
        return true;
    return false;
}

bool use_command(client_t *client, char *cmd, char *arg, char *path)
{
    if (strcmp(cmd, "USER") == 0) {
        login_user(client, arg);
        return true;
    }
    if (strcmp(cmd, "PASS") == 0) {
        set_password(client, arg, path);
        return true;
    }
    if (strcmp(cmd, "CWD") == 0) {
        cwd(client, arg);
        return true;
    }
    if (strcmp(cmd, "CDUP") == 0) {
        cdup(client, arg);
        return true;
    }
    if (use_display_commands(client, cmd, arg))
        return true;
    return false;
}
