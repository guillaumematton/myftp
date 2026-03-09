/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** server_helper
*/

#include "server.h"

struct pollfd sigint_handler_creator(void)
{
    sigset_t sigset;
    struct pollfd fds;
    int sfd = 0;

    sigemptyset(&sigset);
    sigaddset(&sigset, SIGINT);
    sigprocmask(SIG_BLOCK, &sigset, NULL);
    sfd = signalfd(-1, &sigset, 0);
    fds.fd = sfd;
    fds.events = POLLIN;
    return fds;
}

struct pollfd *initialize_pollfds(socket_t *sock)
{
    struct pollfd *fds = malloc(sizeof(struct pollfd) * 102);

    if (fds == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for pollfd array\n");
        return NULL;
    }
    fds[0].fd = sock->fd;
    fds[0].events = POLLIN;
    fds[1] = sigint_handler_creator();
    for (unsigned int i = 2; i < 102; i++) {
        fds[i].fd = -1;
        fds[i].events = 0;
        fds[i].revents = 0;
    }
    return fds;
}

client_t *initialize_clients(void)
{
    client_t *clients = malloc(sizeof(client_t) * 102);

    if (clients == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for client list\n");
        return NULL;
    }
    for (unsigned int i = 0; i < 102; i++) {
        clients[i].fd = 0;
        memset(clients[i].buffer, 0, sizeof(clients[i].buffer));
        clients[i].user_path = NULL;
        clients[i].current_path = NULL;
        clients[i].username = NULL;
        clients[i].sock = NULL;
        clients[i].data_fd[0] = (struct pollfd){.fd = -1, .events = POLLIN};
        clients[i].data_fd[1] = (struct pollfd){.fd = -1, .events = POLLIN};
        clients[i].connected_fd = -1;
        clients[i].in_use = false;
    }
    return clients;
}

void free_server_resources(struct pollfd *fds,
    client_t *clients)
{
    if (fds[0].fd != -1)
        close(fds[0].fd);
    fds = my_free(fds);
    if (clients == NULL)
        return;
    for (unsigned int i = 0; i < 102; i++) {
        if (clients[i].fd != 0) {
            write(clients[i].fd, "221 Server shutting down.\r\n", 27);
            close(clients[i].fd);
        }
        memset(clients[i].buffer, 0, sizeof(clients[i].buffer));
        clients[i].user_path = my_free(clients[i].user_path);
        clients[i].current_path = my_free(clients[i].current_path);
        clients[i].username = my_free(clients[i].username);
        clients[i].sock = close_socket(clients[i].sock);
        if (clients[i].connected_fd != -1)
            close(clients[i].connected_fd);
    }
    clients = my_free(clients);
}

short handle_rvalue(int rvalue)
{
    if (rvalue == -1) {
        if (errno == EINTR)
            return 0;
        perror("Error: poll failed");
        return -1;
    }
    return rvalue;
}
