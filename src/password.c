/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** password
*/

#include "server.h"

void write_password(client_t *client,
    char *password_file, char *clean_password)
{
    int fd = open(password_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
    char *salt = "$6$RX^V3XE$wp8e%%SNZ";

    if (fd == -1) {
        if (client->fd != -1)
            write(client->fd, "451 Internal Server Error.\r\n", 28);
        return;
    }
    write(fd, client->username, strlen(client->username));
    write(fd, ":", 1);
    if (clean_password != NULL)
        write(fd, crypt(clean_password, salt),
            strlen(crypt(clean_password, salt)));
    write(fd, "\n", 1);
    close(fd);
}

bool check_password(char *username, char *password_file, char *clean_password)
{
    char buffer[1024];
    char *user = NULL;
    char *hashed_password = NULL;
    FILE *file = fopen(password_file, "r");

    if (file == NULL)
        return false;
    while (fgets(buffer, sizeof(buffer), file)) {
        user = strtok(buffer, ":");
        if (strcmp(user, username) == 0) {
            fclose(file);
            hashed_password = strtok(NULL, "\n");
            return strcmp(hashed_password, crypt(clean_password,
                    "$6$RX^V3XE$wp8e%%SNZ")) == 0;
        }
    }
    fclose(file);
    return false;
}

bool found_user(char *username, char *password_file)
{
    char buffer[1024];
    char *user = NULL;
    FILE *file = fopen(password_file, "r");

    if (file == NULL)
        return false;
    while (fgets(buffer, sizeof(buffer), file)) {
        user = strtok(buffer, ":");
        if (strcmp(user, username) == 0) {
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

bool password_base_errors(client_t *client,
    char *password, char *password_file)
{
    if (password_file == NULL) {
        write(client->fd, "451 Internal Server Error.\r\n", 28);
        return true;
    }
    if (client->username == NULL) {
        write(client->fd, "332 Need account for login.\r\n", 29);
        return true;
    }
    if (password == NULL) {
        write(client->fd, "501 User must send a password.\r\n", 32);
        return true;
    }
    return false;
}

void set_password(client_t *client,
    char *password, char *path)
{
    char *password_file = malloc(strlen(path) + strlen("passwords") + 2);

    if (password_base_errors(client, password, password_file)) {
        my_free(password_file);
        return;
    }
    strcpy(password_file, path);
    if (path[strlen(path) - 1] != '/')
        strcat(password_file, "/");
    strcat(password_file, "passwords");
    if (inner_set_password(client, password, password_file))
        return;
    write(client->fd, "230 User logged in.\r\n", 21);
    my_free(password_file);
    set_path(client, path);
}
