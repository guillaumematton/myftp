/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** client_helper
*/

#include "server.h"

bool accept_client(struct pollfd *fds, client_t *client, int i)
{
    socklen_t addrlen = sizeof(struct sockaddr_in);
    int new_fd = 0;

    if (fds[i].fd != -1) {
        return true;
    }
    new_fd = accept(fds[0].fd, (struct sockaddr *)&client[i].addr, &addrlen);
    if (new_fd == -1)
        return false;
    client[i].fd = new_fd;
    fds[i].fd = new_fd;
    fds[i].events = POLLIN | POLLOUT;
    write(client[i].fd, "220 Service ready for new user.\r\n", 33);
    return false;
}

bool handle_client_disconnection(client_t *client,
    struct pollfd *fds, char *arg)
{
    if (!(fds->revents & (POLLHUP | POLLERR | POLLNVAL))) {
        if (arg != NULL) {
            write(client->fd, "501 QUIT does not take any argument.\r\n", 38);
            return false;
        }
        write(client->fd, "221 logging out.\r\n", 18);
    }
    close(fds->fd);
    fds->fd = -1;
    fds->events = 0;
    memset(client->buffer, 0, sizeof(client->buffer));
    client->user_path = my_free(client->user_path);
    client->current_path = my_free(client->current_path);
    client->username = my_free(client->username);
    client->sock = close_socket(client->sock);
    if (client->connected_fd != -1)
        close(client->connected_fd);
    return true;
}

void handle_data_connection(client_t *client)
{
    socklen_t len = sizeof(struct sockaddr_in);

    if (poll(client->data_fd, 1, -1) == -1)
        return;
    if (!(client->data_fd[0].events & POLLIN))
        return;
    client->connected_fd = accept(client->data_fd[0].fd,
        client->sock->addr, &len);
    if (client->connected_fd == -1)
        return;
    client->data_fd[1].events = POLLIN | POLLOUT;
}

bool inner_set_password(client_t *client, char *password, char *password_file)
{
    if (found_user(client->username, password_file) &&
        !check_password(client->username, password_file, password)) {
        write(client->fd, "501 Invalid Password.\r\n", 23);
        my_free(password_file);
        return true;
    } else if (!found_user(client->username, password_file)) {
        write(client->fd, "530 Login incorrect.\r\n", 22);
        my_free(password_file);
        return true;
    }
    return false;
}
