/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** client
*/

#include "server.h"

void reset_used_buffer(client_t *client, char *cmd, char *arg)
{
    if (arg != NULL)
        memset(client->buffer, 0, strlen(cmd) + strlen(arg) + 2);
    else
        memset(client->buffer, 0, strlen(cmd) + 2);
}

bool early_exit(char *cmd, struct pollfd *fds,
    client_t *client, char *arg)
{
    if (cmd == NULL)
        return true;
    if (strcmp(cmd, "QUIT") == 0)
        if (handle_client_disconnection(client, fds, arg))
            return true;
    return false;
}

void handle_command(client_t *clients, struct pollfd *fds,
    unsigned int i, char *path)
{
    char *cmd = NULL;
    char *arg = NULL;

    if (clients[i].username != NULL &&
        strcmp(clients[i].username, "Anonymous") == 0 &&
        strcmp("PASS ", strtok(clients[i].buffer, "\r\n")) == 0) {
        cmd = "PASS";
        arg = " ";
    } else if (strstr(clients[i].buffer, " ") == NULL)
        cmd = strtok(clients[i].buffer, "\r\n");
    else {
        cmd = strtok(clients[i].buffer, " ");
        arg = strtok(NULL, "\r\n");
    }
    if (early_exit(cmd, &fds[i], &clients[i], arg))
        return;
    if (!use_command(&clients[i], cmd, arg, path))
        write(clients[i].fd, "500 Command not recognized.\r\n", 29);
    reset_used_buffer(&clients[i], cmd, arg);
}

void handle_client_message(unsigned int i, client_t *clients,
    struct pollfd *fds, char *path)
{
    char temp_buffer[1024];
    int bytes_read = read(fds[i].fd, temp_buffer, sizeof(temp_buffer) - 1);
    bool disconnecting = false;

    if (bytes_read == -1) {
        write(clients[i].fd, "451 Internal server error.\r\n", 28);
        return;
    }
    if (bytes_read == 0 || temp_buffer[bytes_read - 1] == '\0')
        disconnecting = true;
    if (bytes_read != 0) {
        temp_buffer[bytes_read] = '\0';
        strcat(clients[i].buffer, temp_buffer);
    }
    while (strtok(clients[i].buffer, "\r\n") != NULL)
        handle_command(clients, fds, i, path);
    if (disconnecting)
        handle_client_disconnection(&clients[i], &fds[i], "");
}

void handle_clients(socket_t *sock, client_t *clients,
    struct pollfd *fds, char *path)
{
    if (fds[0].revents & POLLIN && fds[0].fd == sock->fd) {
        for (unsigned int j = 1; j < 102 &&
            accept_client(fds, clients, j); j++);
    }
    for (unsigned int i = 2; i < 102; i++) {
        if (clients[i].connected_fd == -1 && clients[i].data_fd[0].fd != -1)
            handle_data_connection(&clients[i]);
        if (fds[i].fd == -1)
            continue;
        if (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
            handle_client_disconnection(&clients[i], &fds[i], "");
            continue;
        }
        if (fds[i].revents & POLLIN && !(fds[i].revents & POLLNVAL))
            handle_client_message(i, clients, fds, path);
    }
}
