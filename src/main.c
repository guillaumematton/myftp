/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** main
*/

#include "server.h"

bool password_file_access(char *temp_path)
{
    client_t anonymous = {.username = "Anonymous", .fd = -1 };
    struct stat st;

    if (stat(temp_path, &st) == 0 && S_ISREG(st.st_mode) &&
        (access(temp_path, W_OK) != 0 || access(temp_path, R_OK) != 0)) {
        fprintf(stderr, "Error: Permissions denied for %s\n", temp_path);
        temp_path = my_free(temp_path);
        return true;
    }
    if (!found_user("Anonymous", temp_path))
        write_password(&anonymous, temp_path, " ");
    temp_path = my_free(temp_path);
    return false;
}

bool create_anonymous_password(char *path)
{
    char *temp_path = malloc(strlen(path) + strlen("/passwords") + 1);

    if (temp_path == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return true;
    }
    strcpy(temp_path, path);
    if (path[strlen(path) - 1] != '/')
        strcat(temp_path, "/");
    strcat(temp_path, "passwords");
    return password_file_access(temp_path);
}

int main([[maybe_unused]] int ac, char **av)
{
    int port = read_arg1(av);
    char *path = get_data_path(av);
    socket_t *sock = NULL;

    if (port == -1 || path == NULL)
        return 84;
    sock = create_socket(port);
    if (sock == NULL) {
        fprintf(stderr, "Error: Unable to create socket\n");
        return 84;
    }
    if (create_anonymous_password(path))
        return 84;
    if (initialize_server(sock, path) == 84) {
        close_socket(sock);
        return 84;
    }
    close_socket(sock);
    return 0;
}
