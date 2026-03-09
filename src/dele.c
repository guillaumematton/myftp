/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** dele
*/

#include "server.h"

bool dele_errors(client_t *client, char *arg)
{
    if (arg == NULL) {
        write(client->fd, "501 DELE requieres an argument.\r\n", 33);
        return true;
    }
    if (strtok(arg, "..") != NULL) {
        write(client->fd, "501 .. is not allowed in the path.\r\n", 36);
        return true;
    }
    if (arg[0] == '/') {
        write(client->fd, "501 DELE cannot start with a slash.\r\n", 37);
        return true;
    }
    return false;
}

void dele(client_t *client, char *arg)
{
    char *temp_path = NULL;

    if (dele_errors(client, arg))
        return;
    temp_path = malloc(strlen(arg) + strlen(client->current_path) + 2);
    if (temp_path == NULL) {
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        return;
    }
    strcat(strcpy(temp_path, client->current_path), arg);
    if (remove(temp_path) == -1)
        write(client->fd, "550 File or folder not found.\r\n", 31);
    else
        write(client->fd, "250 Deleted file or folder.\r\n", 29);
    temp_path = my_free(temp_path);
}
