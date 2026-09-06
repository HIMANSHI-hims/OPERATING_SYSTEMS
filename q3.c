#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define SPACES 3
#define CARS 5

pthread_mutex_t mutex;
pthread_cond_t cond;

int available_spaces = SPACES;


void *car(void *arg)
{
    int id = *(int *)arg;

    /* Enter critical section */
    pthread_mutex_lock(&mutex);

    printf("Car %d wants to park.\n", id);

    /*
       If parking lot is full,
       car must wait.
    */

    while (available_spaces == 0)
    {
        printf("Car %d is WAITING. Parking lot is full.\n", id);

        pthread_cond_wait(&cond, &mutex);
    }

    /*
       A parking space is available.
       Car takes one space.
    */

    available_spaces--;

    printf("Car %d PARKED. Available spaces = %d\n",
           id, available_spaces);

    /* Leave critical section */
    pthread_mutex_unlock(&mutex);


    /*
       Simulate the car being parked
       for 3 seconds.
    */

    sleep(3);


    /*
       Car leaves parking lot.
    */

    pthread_mutex_lock(&mutex);

    available_spaces++;

    printf("Car %d LEFT. Available spaces = %d\n",
           id, available_spaces);

    /*
       Wake up waiting cars.
    */

    pthread_cond_signal(&cond);

    pthread_mutex_unlock(&mutex);

    return NULL;
}


int main()
{
    pthread_t threads[CARS];
    int id[CARS];

    /* Initialize mutex and condition variable */

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);


    /* Create one thread for each car */

    for (int i = 0; i < CARS; i++)
    {
        id[i] = i + 1;

        pthread_create(&threads[i],
                       NULL,
                       car,
                       &id[i]);
    }


    /* Wait for all cars to finish */

    for (int i = 0; i < CARS; i++)
    {
        pthread_join(threads[i], NULL);
    }


    /* Destroy synchronization objects */

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}