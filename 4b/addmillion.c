#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include"common.h"

int account_balance = 0;
pthread_mutex_t lock;

void *increment(void *n)
{
    int *x = (int *)n;
    pthread_mutex_lock(&lock);
    for (int j = 0; j < *x; j++)
    {

        for (int i = 0; i < 1000000; i++)
        {
            account_balance++;
        }
    }
    pthread_mutex_unlock(&lock);
}

int main(int argc, char *argv[])
{
    double start = GetTime();
    if (pthread_mutex_init(&lock, NULL) != 0)
    {
        printf("\n mutex init has failed\n");
        return 1;
    }

    int threadNum = atoi(argv[1]);
    pthread_t th[threadNum];
    int i;
    int amt = 2048/threadNum;
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_create(th + i, NULL, &increment,&amt) != 0)
        {
            perror("Failed to create thread");
            return 1;
        }
        printf("Transaction %d has started\n", i);
    }
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_join(th[i], NULL) != 0)
        {
            return 2;
        }
        printf("Transaction %d has finished\n", i);
    }
    printf("Account Balance is : %d\n", account_balance);

    double end = GetTime();
    printf("Time spent: %lf ms\n\n", (end - start)*1000);

    pthread_mutex_destroy(&lock);
    return 0;
}