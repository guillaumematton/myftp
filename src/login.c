/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** login
*/

#include "server.h"

void free_paths(client_t *client)
{
    client->user_path = my_free(client->user_path);
    client->current_path = my_free(client->current_path);
    close_socket(client->sock);
}

void copy_client_path(client_t *client)
{
    if (mkdir(client->user_path, 0755) == -1 && errno != EEXIST) {
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        free_paths(client);
        return;
    }
    client->current_path = strdup(client->user_path);
    if (client->current_path == NULL) {
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        free_paths(client);
        return;
    }
}

bool set_anonymous_path(client_t *client, char *path)
{
    if (strcmp(client->username, "Anonymous") != 0)
        return false;
    client->user_path = malloc(strlen(path) + 2);
    if (client->user_path == NULL) {
        free_paths(client);
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        return true;
    }
    strcpy(client->user_path, path);
    if (path[strlen(path) - 1] != '/')
        strcat(client->user_path, "/");
    copy_client_path(client);
    return true;
}

void set_path(client_t *client, char *path)
{
    free_paths(client);
    if (set_anonymous_path(client, path))
        return;
    client->user_path = malloc(strlen(path) +
        strlen(client->username) + 2);
    if (client->user_path == NULL) {
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        free_paths(client);
        return;
    }
    strcpy(client->user_path, path);
    if (path[strlen(path) - 1] != '/')
        strcat(client->user_path, "/");
    strcat(client->user_path, client->username);
    strcat(client->user_path, "/");
    copy_client_path(client);
}

void login_user(client_t *client, char *username)
{
    if (username == NULL) {
        write(client->fd, "501 You must send a username.\r\n", 31);
        return;
    }
    client->username = my_free(client->username);
    client->username = strdup(username);
    if (client->username == NULL)
        write(client->fd, "451 Internal Server Error.\r\n", 28);
    write(client->fd, "331 User name okay, need password.\r\n", 36);
}
