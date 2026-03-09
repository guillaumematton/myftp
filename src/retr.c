/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** retr
*/

#include "server.h"

bool more_retr_errors(client_t *client, char *arg)
{
    if (client->in_use) {
        write(client->fd, "425 Connection already in use.\r\n", 32);
        return true;
    }
    if (strtok(arg, "..") != NULL) {
        write(client->fd,
            "501 RETR does not allow '..' in the argument.\r\n", 47);
        return true;
    }
    if (arg[0] == '/') {
        write(client->fd,
            "501 RETR does not allow absolute paths in the argument.\r\n", 57);
        return true;
    }
    return false;
}

bool retr_errors(client_t *client, char *arg)
{
    if (arg == NULL) {
        write(client->fd, "501 RETR requires an argument.\r\n", 32);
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
    if (more_retr_errors(client, arg))
        return true;
    return false;
}

void end_retr(client_t *client, ssize_t bytes_read, FILE *file)
{
    fclose(file);
    if (bytes_read == -1) {
        write(client->fd, "451 Could not write to destination file.\r\n", 42);
        return;
    }
    write(client->fd, "226 RETR completed, closing data connection.\r\n", 46);
    close(client->connected_fd);
    client->connected_fd = -1;
    close_socket(client->sock);
}

void send_file(client_t *client, char *arg)
{
    FILE *file = fopen(arg, "rb");
    char buffer[1024];
    ssize_t bytes_read;
    unsigned char rvalue;

    if (file == NULL) {
        write(client->fd, "451 Could not open destination file.\r\n", 38);
        return;
    }
    write(client->fd, "150 File status okay; opening data connection.\r\n", 48);
    for (bytes_read = fread(buffer, sizeof(buffer) - 2, 1, file)
        ; bytes_read > 0; bytes_read = fread(
            buffer, sizeof(buffer) - 2, 1, file)) {
        rvalue = inner_loop_retr(buffer, bytes_read, file, client);
        if (rvalue == 1)
            return;
        if (rvalue == 2)
            break;
    }
    end_retr(client, bytes_read, file);
}

void retr(client_t *client, char *arg)
{
    pid_t pid = 0;

    if (retr_errors(client, arg))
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
    send_file(client, arg);
    client->in_use = false;
    exit(0);
}
