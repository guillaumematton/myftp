/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** pasv
*/

#include "server.h"

char *get_local_ip_address(client_t *client)
{
    char hostname[256];
    struct hostent *info;

    if (gethostname(hostname, sizeof(hostname)) == -1) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return NULL;
    }
    info = gethostbyname(hostname);
    if (info == NULL) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return NULL;
    }
    return inet_ntoa(*((struct in_addr *)info->h_addr_list[0]));
}

bool pasv_socket_errors(client_t *client, socket_t *sock)
{
    unsigned int size = sizeof(struct sockaddr_in);

    if (bind(sock->fd, (const struct sockaddr *)sock->addr,
            sizeof(struct sockaddr_in)) == -1) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        close_socket(sock);
        return true;
    }
    if (getsockname(sock->fd, (struct sockaddr *)sock->addr, &size) < 0) {
        perror("getsockname");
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

socket_t *create_pasv_socket(client_t *client)
{
    socket_t *sock = create_socket(0);

    if (sock == NULL) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return NULL;
    }
    if (pasv_socket_errors(client, sock))
        return NULL;
    return sock;
}

void pasv(client_t *client, char *arg)
{
    char *ip_address = NULL;

    if (arg != NULL) {
        write(client->fd, "501 PASV does not take any argument.\r\n", 38);
        return;
    }
    ip_address = get_local_ip_address(client);
    client->sock = create_pasv_socket(client);
    if (client->sock == NULL)
        return;
    dprintf(client->fd, "227 Entering Passive Mode (%s,%d,%d)\r\n",
        ip_address, htons(client->sock->addr->sin_port) / 256,
        htons(client->sock->addr->sin_port) % 256);
    client->data_fd[0].fd = client->sock->fd;
}
