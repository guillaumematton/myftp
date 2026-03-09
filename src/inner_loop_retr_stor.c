/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** inner_loop_retr_stor
*/

#include "server.h"

unsigned char inner_loop_stor(char buffer[1024],
    ssize_t bytes_read, FILE *file, client_t *client)
{
    if (strtok(buffer, "\r\n") == NULL)
        return 0;
    for (char *token = strtok(buffer, "\r\n"); token != NULL
        ; token = strtok(NULL, "\r\n"))
        if (fwrite(token, bytes_read, 1, file) == 0) {
            write(client->fd,
                "451 Could not write to destination file.\r\n", 42);
            fclose(file);
            return 1;
        }
    if (buffer[bytes_read - 1] == '\0')
        return 2;
    return 0;
}

unsigned char inner_loop_retr(char buffer[1024],
    ssize_t bytes_read, FILE *file, client_t *client)
{
    buffer[bytes_read] = '\r';
    buffer[bytes_read + 1] = '\n';
    if (write(client->connected_fd, buffer, bytes_read + 2) == -1) {
        write(client->fd, "451 Could not write to connection.\r\n", 36);
        fclose(file);
        return 1;
    }
    if (buffer[bytes_read - 1] == '\0')
        return 2;
    return 0;
}
