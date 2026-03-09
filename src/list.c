/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** list
*/

#include "server.h"

bool list_errors(client_t *client, char *arg)
{
    if (arg != NULL) {
        write(client->fd, "501 LIST does not take any arguments.\r\n", 39);
        return true;
    }
    if (client->user_path == NULL) {
        write(client->fd, "530 Not logged in.\r\n", 20);
        return true;
    }
    if (client->sock == NULL) {
        write(client->fd, "425 Use PORT or PASV command first.\r\n", 37);
        return true;
    }
    if (client->in_use) {
        write(client->fd, "425 Connection already in use.\r\n", 32);
        return true;
    }
    return false;
}

void end_list(client_t *client, DIR *dir)
{
    closedir(dir);
    write(client->fd, "226 LIST completed, closing data connection\r\n", 45);
    close(client->connected_fd);
    client->connected_fd = -1;
    close_socket(client->sock);
}

void send_list(client_t *client)
{
    DIR *dir = NULL;
    struct dirent *entry;

    dir = opendir(client->current_path);
    if (dir == NULL) {
        write(client->fd, "451 Could not open directory.\r\n", 31);
        return;
    }
    write(client->fd, "150 Sending the directory listing.\r\n", 36);
    for (entry = readdir(dir); entry != NULL; entry = readdir(dir)) {
        if (strcmp(entry->d_name, ".") != 0
            && strcmp(entry->d_name, "..") != 0) {
            write(client->connected_fd, entry->d_name, strlen(entry->d_name));
            write(client->connected_fd, "\r\n", 2);
        }
    }
    end_list(client, dir);
}

void list(client_t *client, char *arg)
{
    pid_t pid = 0;

    if (list_errors(client, arg))
        return;
    pid = fork();
    if (pid == -1)
        write(client->fd, "451 Internal server error.\r\n", 28);
    if (pid != 0)
        return;
    client->in_use = true;
    if (client->connected_fd == -1)
        write(client->fd, "350 Awaiting connection for transfer.\r\n", 39);
    while (client->connected_fd == -1)
        handle_data_connection(client);
    send_list(client);
    client->in_use = false;
    exit(0);
}
