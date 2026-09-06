#include<stdio.h>
#include<pthread.h>
#include<unistd.h>
#include<time.h>
#include<errno.h>
#define TIMEOUT 5
pthread_mutex_t printer;
pthread_mutex_t scanner;
void *lock_t1(void *arg)
{
    struct timespec ts;
    ts.tv_sec=0;
    pthread_mutex_lock(&printer);
    printf("Thread 1 has locked printer\n");
    sleep(1);
    printf("Thread 1 is trying to lock scanner\n");
    ts.tv_sec+=TIMEOUT;
    if(pthread_mutex_timedlock(&scanner,&ts)==ETIMEDOUT)
    {
        printf("Thread 1 has timed out while trying to lock scanner\n");
        pthread_mutex_unlock(&printer);
    }
    pthread_mutex_unlock(&scanner);
    pthread_mutex_unlock(&printer);
}
void *lock_t2(void *arg)
{
    struct timespec ts;
    ts.tv_sec=0;
    pthread_mutex_lock(&scanner);
    printf("Thread 2 has locked scanner\n");
    sleep(1);
    printf("Thread 2 is trying to lock printer\n");
    ts.tv_sec+=TIMEOUT;
    if(pthread_mutex_timedlock(&printer,&ts)==ETIMEDOUT)
    {
        printf("Thread 2 has timed out while trying to lock printer\n");
        pthread_mutex_unlock(&scanner);
    }
    pthread_mutex_unlock(&printer);
    pthread_mutex_unlock(&scanner);
}
void *t1_fix(void *arg)
{
    pthread_mutex_lock(&printer);
    printf("Thread 1 has locked printer\n");
    sleep(1);
    printf("Thread 1 is trying to lock the scanner\n");
    pthread_mutex_lock(&scanner);
    printf("Thread 1 has locked the scanner\n");
    pthread_mutex_unlock(&scanner);
    pthread_mutex_unlock(&printer);
}
void *t2_fix(void *arg)
{
    pthread_mutex_lock(&printer);
    printf("Thread 2 has locked printer\n");
    sleep(1);
    printf("Thread 2 is trying to lock the scanner\n");
    pthread_mutex_lock(&scanner);
    printf("Thread 2 has locked the scanner\n");
    pthread_mutex_unlock(&scanner);
    pthread_mutex_unlock(&printer);
}
int main()
{
    pthread_t t1,t2;
    pthread_mutex_init(&printer,NULL);
    pthread_mutex_init(&scanner,NULL);
    pthread_create(&t1,NULL,lock_t1,NULL);
    pthread_create(&t2,NULL,lock_t2,NULL);
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_create(&t1,NULL,t1_fix,NULL);
    pthread_create(&t2,NULL,t2_fix,NULL);
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_mutex_destroy(&printer);
    pthread_mutex_destroy(&scanner);
    return 0;
}