/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** noop
*/

#include "server.h"

void noop(client_t *client, char *cmd)
{
    if (cmd != NULL) {
        write(client->fd, "501 NOOP does not take any argument.\r\n", 38);
        return;
    }
    write(client->fd, "200 OK\r\n", 8);
}
