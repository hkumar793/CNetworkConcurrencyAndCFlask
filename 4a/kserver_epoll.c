#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/epoll.h>
#include <fcntl.h>

#define size 100
#define MAX_EVENTS 512
#define BACKLOG 5

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        printf("Usage: %s <server_port>\n", argv[0]);
        return -1;
    }

    int port = atoi(argv[1]);

    int server_fd;
    struct sockaddr_in server_address, client_address;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        printf("Socket creation is unsucessful\n");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr=INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(server_fd, BACKLOG) < 0)
    {
        printf("listen failed\n");
        exit(1);
    }

    char server_msg[] ="World";
    char client_msg[size] = {0};
    int addrlen=sizeof(client_address);

    int epoll_fd = epoll_create1(0);
    if (epoll_fd<0) {
        printf("epoll_create1 failed\n");
        exit(1);
    }

    struct epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = server_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event) == -1) {
        printf("epoll_ctl failed\n");
        exit(1);
    }
    struct epoll_event events[MAX_EVENTS];
    while (1)
    {
        printf("\n");
        int client_fds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (client_fds<0) {
            perror("epoll_wait");
            break;
        }
        for (int i = 0; i < client_fds; i++)
        {
            if (events[i].data.fd == server_fd) {
                int new_socket = accept(server_fd, (struct sockaddr *)&client_address, &addrlen);
                if (new_socket < 0) {
                    perror("Accept failed");
                    continue;
                }
                printf("Connected to client with address %s\n", inet_ntoa(client_address.sin_addr));

                int flags = fcntl(new_socket, F_GETFL, 0);
                if (flags < 0) {
                    perror("fcntl get failed");
                    close(new_socket);
                    continue;
                }
                if (fcntl(new_socket, F_SETFL, flags | O_NONBLOCK) < 0) {
                    perror("fcntl set failed");
                    close(new_socket);
                    continue;
                }
                event.events = EPOLLIN | EPOLLET;
                event.data.fd = new_socket;

                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, new_socket, &event);
            }
            else {
                    int new_socket=events[i].data.fd;
                    recv(new_socket, client_msg, size, 0);
                    printf("Message received from client: %s", client_msg);
                    memset(client_msg, 0, size);

                    printf("\nMessage send from server-----> %s\n", server_msg);
                    send(new_socket, server_msg, sizeof(server_msg), 0);

                    close(new_socket);
                    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, new_socket, NULL);
        }
    }
    }
    close(server_fd);
    return 0;
}
