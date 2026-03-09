/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** help
*/

#include "server.h"

void help_for_data_actions(client_t *client)
{
    write(client->fd,
        "PORT <param> - Set the data connection port.\r\n", 46);
    write(client->fd,
        "PASV - Set the data connection port in passive mode.\r\n", 54);
    write(client->fd,
        "STOR <param> - Store a file on the server.\r\n", 44);
    write(client->fd,
        "RETR <param> - Retrieve a file from the server.\r\n", 49);
    write(client->fd,
        "LIST - List files in the current directory.\r\n", 45);
    write(client->fd,
        "DELE <param> - Delete a file from the server.\r\n", 47);
    write(client->fd, "PWD - Print working directory.\r\n", 32);
    write(client->fd, "HELP - Display this help text.\r\n", 32);
    write(client->fd, "NOOP - Do nothing.\r\n", 21);
}

void help(client_t *client, char *cmd)
{
    if (cmd != NULL) {
        write(client->fd, "501 HELP does not take in arguments.\r\n", 38);
        return;
    }
    write(client->fd, "214 Help text follows.\r\n", 24);
    write(client->fd, "USER <param> - Login with a username.\r\n", 39);
    write(client->fd, "PASS <param> - Provide password.\r\n", 34);
    write(client->fd, "CWD <param> - Change working directory.\r\n", 41);
    write(client->fd, "CDUP - Change to parent directory.\r\n", 36);
    write(client->fd, "QUIT - Close the connection.\r\n", 30);
    help_for_data_actions(client);
}
