#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#define MAX_TASKS 10000

typedef struct Task
{
    char type;
    long number;
} Task;

// Global variables
long sum = 0;
long odd = 0;
long even = 0;
long min = INT_MAX;
long max = INT_MIN;
bool done = false;

Task taskQueue[MAX_TASKS];
int front = 0;
int rear = 0;

pthread_cond_t condQueue;
pthread_mutex_t lock,mutexQueue;
long totaltask=0;
long totaltasks_complete = 0;

void processtask(Task *task)
{
    if (task->type == 'p')
    {
        
        // simulate burst time
        sleep(task->number);
        pthread_mutex_lock(&lock);
        // update global variables
        sum += task->number;
        if (task->number % 2 == 1)
        {
            odd++;
        }
        else
        {
            even++;
        }
        if (task->number < min)
        {
            min = task->number;
        }
        if (task->number > max)
        {
            max = task->number;
        }
        pthread_mutex_unlock(&lock);
        printf("Task completed\n");
    }
    else if (task->type == 'w')
    { // waiting period
        sleep(task->number);
        printf("Wait Over\n");
    }
    else
    {
        printf("ERROR: Type Unrecognizable: '%c'\n", task->type);
        totaltasks_complete++;
        return;
        // exit(EXIT_FAILURE);
    }
    pthread_mutex_lock(&mutexQueue);
    totaltasks_complete++;
    pthread_cond_broadcast(&condQueue); 
    pthread_mutex_unlock(&mutexQueue);
}

void create_task(Task task)
{
    pthread_mutex_lock(&mutexQueue);
    if ((rear + 1) % MAX_TASKS == front)
    {
        printf("Queue is full, cannot submit task.\n");
    }
    else
    {
        taskQueue[rear] = task;
        rear = (rear + 1) % MAX_TASKS; // Wrap around
        pthread_cond_signal(&condQueue);
    }
    pthread_mutex_unlock(&mutexQueue);
}

void *start_thread()
{
    while (1)
    {
        Task task;

        pthread_mutex_lock(&mutexQueue);

        while (front == rear) { 
            if (totaltasks_complete >= totaltask) {
                pthread_mutex_unlock(&mutexQueue);
                return NULL;
            }
            pthread_cond_wait(&condQueue, &mutexQueue); 
        }

        task = taskQueue[front];
        front = (front + 1) % MAX_TASKS;
        pthread_mutex_unlock(&mutexQueue);

        processtask(&task);
    }
}

int main(int argc, char *argv[])
{
    if (pthread_mutex_init(&lock, NULL) != 0)
    {
        printf("\n mutex init has failed\n");
        return 1;
    }
    if (argc != 3)
    {
        printf("Usage: sum <infile> <number of threads>\n");
        exit(EXIT_FAILURE);
    }
    char *fn = argv[1];
    int num_of_threads = atoi(argv[2]);
    pthread_t threads_pool[num_of_threads];
    pthread_mutex_init(&mutexQueue, NULL);
    pthread_cond_init(&condQueue, NULL);

    // Read from file
    FILE *fin = fopen(fn, "r");
    
    fscanf(fin, "%ld\n", &totaltask);
    printf("The number of tasks are : %ld \n",totaltask);

    for (int i = 0; i < num_of_threads; i++)
    {
        if (pthread_create(&threads_pool[i], NULL, &start_thread, NULL) != 0)
        {
            perror("Failed to create the thread");
        }
    }

    char type;
    long num;

    while (fscanf(fin, "%c %ld\n", &type, &num) == 2)
    {
        Task task = {type, num};
        create_task(task);
    }

    for (int i = 0; i < num_of_threads; i++)
    {
        if (pthread_join(threads_pool[i], NULL) != 0)
        {
            perror("Failed to join the thread");
        }
    }
    pthread_mutex_destroy(&mutexQueue);
    pthread_cond_destroy(&condQueue);

    fclose(fin);
    // Print global variables
    printf("%ld %ld %ld %ld %ld\n", sum, odd, even, min, max);

    return (EXIT_SUCCESS);
}
