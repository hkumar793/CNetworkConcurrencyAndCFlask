#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define size 100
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
    server_address.sin_addr.s_addr = INADDR_ANY;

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

    while (1)
    {
        printf("\n");
        int new_socket = accept(server_fd, (struct sockaddr *)&client_address, (socklen_t *)&addrlen);
        if (new_socket < 0)
        {
            printf("Accept failed\n");
            exit(1);
        }
        else
        {
            printf("Connected to client with address %s\n", inet_ntoa(client_address.sin_addr));
        }

        recv(new_socket, client_msg, size, 0);
        printf("Message received from client: %s", client_msg);
        memset(client_msg, 0, size);

        printf("\nMessage send from server-----> %s\n",server_msg);
        send(new_socket, server_msg, sizeof(server_msg), 0);
        close(new_socket);
    }
    close(server_fd);
}
