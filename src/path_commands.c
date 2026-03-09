/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** path_commands
*/

#include "server.h"

int find_second_to_last_occurrence(const char *str, char ch)
{
    int last_index = -1;
    int second_last_index = -1;

    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == ch) {
            second_last_index = last_index;
            last_index = i;
        }
    return second_last_index;
}

char *cwd_tmp_path(client_t *client, char *subpath)
{
    char *temp_path = malloc(sizeof(client->current_path)
        + sizeof(subpath) + 2);

    if (temp_path == NULL) {
        write(client->fd, "451 Internal server error.\r\n", 28);
        return NULL;
    }
    strcat(strcpy(temp_path, client->current_path), subpath);
    if (temp_path[strlen(temp_path) - 1] != '/')
        strcat(temp_path, "/");
    if (!is_directory(temp_path)) {
        write(client->fd, "550 Directory does not exist.\r\n", 31);
        temp_path = my_free(temp_path);
        return NULL;
    }
    return temp_path;
}

bool cwd_errors(client_t *client, char *subpath)
{
    if (subpath == NULL) {
        write(client->fd, "501 CWD requires an argument.\r\n", 31);
        return true;
    }
    if (strstr(subpath, "..") != NULL) {
        write(client->fd,
            "501 Path cannot have a \"..\" reference in it.\r\n", 46);
        return true;
    }
    if (subpath[0] == '/') {
        write(client->fd, "501 CWD does not accept absolute paths.\r\n", 41);
        return true;
    }
    return false;
}

void cwd(client_t *client, char *subpath)
{
    char *temp_path = NULL;

    if (cwd_errors(client, subpath))
        return;
    temp_path = cwd_tmp_path(client, subpath);
    if (temp_path == NULL)
        return;
    client->current_path = my_free(client->current_path);
    client->current_path = temp_path;
    write(client->fd, "250 Directory successfully changed.\r\n", 37);
}

void cdup(client_t *client, char *arg)
{
    if (arg != NULL) {
        write(client->fd, "501 CDUP does not take any argument.\r\n", 38);
        return;
    }
    if (strcmp(client->current_path, client->user_path) == 0) {
        write(client->fd, "501 Already in highest folder.\r\n", 32);
        return;
    }
    client->current_path[
        find_second_to_last_occurrence(
            client->current_path, '/') + 1] = '\0';
    write(client->fd, "200 Successfully went up a directory.\r\n", 39);
}
