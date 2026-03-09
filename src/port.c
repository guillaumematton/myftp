/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** pasv
*/

#include "server.h"

bool port_socket_errors(client_t *client, socket_t *sock)
{
    unsigned int size = sizeof(struct sockaddr_in);

    if (bind(sock->fd, (const struct sockaddr *)sock->addr,
            sizeof(struct sockaddr_in)) == -1) {
        write(client->fd, "501 Port already in use.\r\n", 26);
        close_socket(sock);
        return true;
    }
    if (getsockname(sock->fd, (struct sockaddr *)sock->addr, &size) < 0) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        close_socket(sock);
        return true;
    }
    if (listen(sock->fd, 5) == -1) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        close_socket(sock);
        return true;
    }
    return false;
}

socket_t *create_port_socket(client_t *client, char *arg)
{
    socket_t *sock = create_socket(atoi(arg));

    if (sock == NULL) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return NULL;
    }
    if (port_socket_errors(client, sock))
        return NULL;
    return sock;
}

void port(client_t *client, char *arg)
{
    char *ip_address = NULL;

    if (arg == NULL) {
        write(client->fd, "501 PORT requires an argument.\r\n", 32);
        return;
    }
    if (!is_number(arg) || atoi(arg) > 65535) {
        write(client->fd, "501 PORT requires a valid port number.\r\n", 40);
        return;
    }
    ip_address = get_local_ip_address(client);
    client->sock = create_port_socket(client, arg);
    if (client->sock == NULL)
        return;
    dprintf(client->fd, "220 PORT (%s,%d,%d).\r\n",
        ip_address, htons(client->sock->addr->sin_port) / 256,
        htons(client->sock->addr->sin_port) % 256);
    client->data_fd[0].fd = client->sock->fd;
}
