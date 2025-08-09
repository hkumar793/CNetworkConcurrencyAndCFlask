#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

 
#define size 100
#define MAX_CLIENTS 4096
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

    fd_set ready_sock;
    int max_sd;
    int client_fd[MAX_CLIENTS] = {0};  

    while (1)
    {
        printf("\n");
        FD_ZERO(&ready_sock);
        FD_SET(server_fd,&ready_sock);
        max_sd = server_fd;

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_fd[i] > 0) {
                FD_SET(client_fd[i], &ready_sock);
            }
        }

        if (select(MAX_CLIENTS + 1, &ready_sock, NULL, NULL, NULL) < 0) {
            perror("Select failed\n");
            break;
        }       

        int new_socket=0;
        if (FD_ISSET(server_fd, &ready_sock)) {
            new_socket = accept(server_fd, (struct sockaddr *)&client_address, (socklen_t*)&addrlen);
            if (new_socket < 0) {
                if(errno & (EMFILE | ENFILE) == 0){
                    perror("Accept failed");
                    return -1;
                }
            }
            
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_fd[i] == 0) {
                    client_fd[i] = new_socket;
                    break;
                }
            }
        }
            
        for (int i = 0; i < MAX_CLIENTS; i++) {
            int sock = client_fd[i];
            if (FD_ISSET(sock, &ready_sock)) {
                printf("Connected to client with address %s\n", inet_ntoa(client_address.sin_addr));

                recv(sock, client_msg, size, 0);
                printf("Message received from client: %s", client_msg);
                memset(client_msg, 0, size);

                printf("\nMessage send from server-----> %s\n",server_msg);
                send(sock, server_msg, sizeof(server_msg), 0);
                close(sock);
                client_fd[i]=0;
            }
        }
    }
    close(server_fd);
}
