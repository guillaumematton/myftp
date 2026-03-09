/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** pwd
*/

#include "server.h"

void pwd(client_t *client, char *arg)
{
    char *temp_path = NULL;

    if (arg != NULL) {
        write(client->fd, "501 PWD does not take any argument.\r\n", 37);
        return;
    }
    if (client->user_path == NULL) {
        write(client->fd, "530 Not logged in.\r\n", 20);
        return;
    }
    temp_path = malloc(strlen(client->current_path +
            strlen(client->user_path) - 1) + 7);
    if (temp_path == NULL) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return;
    }
    strcat(strcpy(temp_path, "257 "),
        client->current_path + strlen(client->user_path) - 1);
    write(client->fd, strcat(temp_path, "\r\n"), strlen(temp_path));
    my_free(temp_path);
}
