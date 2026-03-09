/*
** EPITECH PROJECT, 2026
** myftp
** File description:
** server
*/

#ifndef SERVER_H_
    #define SERVER_H_

    #define _GNU_SOURCE
    #include <stdbool.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/stat.h>
    #include <string.h>
    #include <fcntl.h>
    #include <errno.h>
    #include <crypt.h>
    #include <time.h>
    #include <signal.h>
    #include <unistd.h>
    #include <netdb.h>
    #include <sys/signalfd.h>
    #include <dirent.h>
    #include "socket.h"

bool is_number(const char *str);
void set_path(client_t *client, char *path);
void login_user(client_t *client, char *username);
int read_arg1(char **args);
bool is_directory(const char *path);
char *get_data_path(char **argv);
socket_t *create_socket(int port);
void *close_socket(socket_t *sock);
bool check_password(char *username, char *password_file, char *clean_password);
bool inner_set_password(client_t *client, char *password, char *password_file);
void write_password(client_t *client,
    char *password_file, char *clean_password);
bool found_user(char *username, char *password_file);
int initialize_server(socket_t *sock, char *path);
void *my_free(void *ptr);
void handle_clients(socket_t *sock, client_t *clients,
    struct pollfd *fds, char *path);
struct pollfd *initialize_pollfds(socket_t *sock);
client_t *initialize_clients(void);
void free_server_resources(struct pollfd *fds,
    client_t *clients);
short handle_rvalue(int rvalue);
void set_password(client_t *client,
    char *password, char *path);
void cdup(client_t *client, char *arg);
void cwd(client_t *client, char *subpath);
void pwd(client_t *client, char *arg);
bool accept_client(struct pollfd *fds, client_t *client, int i);
bool handle_client_disconnection(client_t *client,
    struct pollfd *fds, char *arg);
void help(client_t *client, char *cmd);
void noop(client_t *client, char *cmd);
char *get_local_ip_address(client_t *client);
void pasv(client_t *client, char *arg);
void port(client_t *client, char *arg);
void list(client_t *client, char *arg);
void handle_data_connection(client_t *client);
bool use_command(client_t *client, char *cmd, char *arg, char *path);
void dele(client_t *client, char *arg);

void stor(client_t *client, char *arg);
unsigned char inner_loop_stor(char buffer[1024],
    ssize_t bytes_read, FILE *file, client_t *client);

void retr(client_t *client, char *arg);
unsigned char inner_loop_retr(char buffer[1024],
    ssize_t bytes_read, FILE *file, client_t *client);

#endif /* !SERVER_H_ */
