/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** socket
*/

#ifndef SOCKET_H_
    #define SOCKET_H_

    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <poll.h>

typedef struct socket_s {
    int fd;
    struct sockaddr_in *addr;
} socket_t;

typedef struct client_s {
    int fd;
    struct sockaddr_in addr;
    char buffer[1024];
    char *user_path;
    char *current_path;
    char *username;
    socket_t *sock;
    struct pollfd data_fd[2];
    int connected_fd;
    bool in_use;
} client_t;

#endif /* !SOCKET_H_ */
