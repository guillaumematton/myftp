/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** server
*/

#include "server.h"

bool sigint_catched(struct pollfd *fds)
{
    struct signalfd_siginfo info;

    if (fds[1].revents & POLLIN) {
        read(fds[1].fd, &info, sizeof(info));
        if (info.ssi_signo == SIGINT) {
            printf("Server shutting down...\n");
            return true;
        }
    }
    return false;
}

int server_loop(socket_t *sock, char *path)
{
    struct pollfd *fds = initialize_pollfds(sock);
    client_t *clients = initialize_clients();

    if (fds == NULL || clients == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for server\n");
        free_server_resources(fds, clients);
        return 84;
    }
    while (true) {
        if (handle_rvalue(poll(fds, 102, -1)) == -1) {
            printf("Server shutting down...\n");
            break;
        }
        if (sigint_catched(fds))
            break;
        handle_clients(sock, clients, fds, path);
    }
    free_server_resources(fds, clients);
    return 0;
}

int initialize_server(socket_t *sock, char *path)
{
    if (bind(sock->fd, (const struct sockaddr *)sock->addr,
            sizeof(struct sockaddr_in)) == -1) {
        fprintf(stderr, "Error: Unable to bind socket\n");
        return 84;
    }
    if (listen(sock->fd, 102) == -1) {
        fprintf(stderr, "Error: Unable to listen on socket\n");
        return 84;
    }
    if (server_loop(sock, path) == 84)
        return 84;
    return 0;
}
