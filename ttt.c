#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
int *z;

void *routine1(void *arg)
{
    int x = 5;

    z = &x;
    printf("&x==> %p \n", &x);
    sleep(5);
    return (NULL);
}

void *routine2(void *arg)
{
    sleep(1);
    int *t = z;

    printf("&t==> %p \n", &t);
    printf("t==> %p \n", t);
    printf("*t==> %d \n", *t);
    return (NULL);
}


int main()
{
    pthread_t   t1;
    pthread_t   t2;

    pthread_create(&t1, NULL, routine1, NULL);
    pthread_create(&t2, NULL, routine2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
}