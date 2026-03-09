/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** socket
*/

#include "server.h"

void *my_free(void *ptr)
{
    if (ptr != NULL) {
        free(ptr);
    }
    ptr = NULL;
    return ptr;
}

struct sockaddr_in *create_addr_in(__uint16_t port)
{
    struct sockaddr_in *addr = malloc(sizeof(struct sockaddr_in));

    if (addr == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for address\n");
        return NULL;
    }
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = INADDR_ANY;
    addr->sin_port = htons(port);
    return addr;
}

socket_t *create_socket(int port)
{
    socket_t *sock = malloc(sizeof(socket_t));

    if (sock == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for socket\n");
        return NULL;
    }
    sock->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock->fd == -1) {
        fprintf(stderr, "Error: Unable to create socket\n");
        sock = my_free(sock);
        return NULL;
    }
    sock->addr = create_addr_in(port);
    if (sock->addr == NULL) {
        close(sock->fd);
        sock = my_free(sock);
        return NULL;
    }
    return sock;
}

void *close_socket(socket_t *sock)
{
    if (sock != NULL) {
        sock->addr = my_free(sock->addr);
        close(sock->fd);
    }
    sock = my_free(sock);
    return sock;
}
