#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>

#define size 100
#define TASK_QUEUE_SIZE 10000

pthread_mutex_t queue_mutex;
pthread_cond_t queue_cond;
int no_of_threads;
int task_queue[TASK_QUEUE_SIZE];
int front = 0;
int rear = 0;
int task_count=0;

void *client_handle(void *arg) {
    while (1) {
        pthread_mutex_lock(&queue_mutex);
        
        // Wait for a task to be available
        while (task_count == 0) {
            pthread_cond_wait(&queue_cond, &queue_mutex);
        }
        
        // Get the next client socket from the queue
        int client_socket = task_queue[front];
        front = (front + 1) % TASK_QUEUE_SIZE;
        task_count--;

        pthread_mutex_unlock(&queue_mutex);

        // Handle the client connection
        char server_msg[] = "World";
        char client_msg[size] = {0};

        recv(client_socket, client_msg, size, 0);
        printf("Message received from client: %s\n", client_msg);
        memset(client_msg, 0, size);

        printf("Message sent from server-----> %s\n", server_msg);
        send(client_socket, server_msg, sizeof(server_msg), 0);
        close(client_socket);
    }
}

void add_task(int client_socket) {

    pthread_mutex_lock(&queue_mutex);
    if ((rear + 1) % TASK_QUEUE_SIZE != front) {
        task_queue[rear] = client_socket;
        rear = (rear + 1) % TASK_QUEUE_SIZE;
        task_count++;
        pthread_cond_signal(&queue_cond);
    } else {
        printf("Task queue is full. Dropping the connection.\n");
        close(client_socket);
    }
    pthread_mutex_unlock(&queue_mutex);

}


int main(int argc, char *argv[])
{

    if (argc != 3)
    {
        printf("Usage: %s <server_port> <thread pool size>\n", argv[0]);
        return -1;
    }

    int port = atoi(argv[1]);
    int no_of_threads = atoi(argv[2]);

    pthread_mutex_init(&queue_mutex, NULL);
    pthread_cond_init(&queue_cond, NULL);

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

    if (listen(server_fd, 10) < 0)
    {
        printf("listen failed\n");
        exit(1);
    }

    pthread_t thread_pool[no_of_threads];
    for (int i = 0; i < no_of_threads; i++) {
        pthread_create(&thread_pool[i], NULL, &client_handle, NULL);
    }

    int addrlen=sizeof(client_address);

    while (1)
    {
        printf("\n");
        int new_socket = accept(server_fd, (struct sockaddr *)&client_address, (socklen_t *)&addrlen);
        if (new_socket < 0)
        {
            printf("Accept failed\n");
            continue;
        }
        else
        {
            printf("Connected to client with address %s\n", inet_ntoa(client_address.sin_addr));
        }

        add_task(new_socket);
    }

    close(server_fd);
    pthread_mutex_destroy(&queue_mutex);
    pthread_cond_destroy(&queue_cond);
}
