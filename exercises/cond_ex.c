#include "start_data.h"

struct timespec get_deadline(long ms_time)
{
    struct timespec ts;

    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += ms_time / 1000;
    ts.tv_nsec += (ms_time % 1000) * 1000000;
    if (ts.tv_nsec >= 1000000000L)
    {
        ts.tv_sec += 1;
        ts.tv_nsec -= 1000000000L;
    }
    return (ts);
}


void *worker_routine(void *arg)
{
    t_srbay    *worker;
    struct timespec ts;
    int         ret;

    worker = arg;
    ts = get_deadline(3000000);
    pthread_mutex_lock(&worker->chose);
    ret = pthread_cond_timedwait(&worker->cond, &worker->chose, &ts);
    printf("%d\n", ret);
    if (ret == 0)
    printf("oui mar7ba\n");
    else
    {
        printf("%d\n", ret);
        printf("commande or leave\n");
    }
    return (NULL);
}

void *custume_routine(void *arg)
{
    t_costumer *costumer;
    t_srbay *srbay;

    costumer = arg;
    srbay = costumer->srbay;
    usleep(10000000);
    pthread_cond_broadcast(&srbay->cond);
    return (NULL);
}

int main(void)
{
    t_costumer *cos;
    t_srbay *ser;
    struct timeval tv;
    struct timespec ts;

    ser = malloc(sizeof(t_srbay));
    cos = malloc(sizeof(t_costumer));
    ser->id = 20;
    cos->id = 40;
    cos->srbay = ser;
    pthread_cond_init(&ser->cond, NULL);
    pthread_mutex_init(&ser->chose, NULL);
    pthread_create(&cos->thread, NULL, custume_routine, cos);
    pthread_create(&ser->thread, NULL, worker_routine, ser);
    printf("-----------------\n");
    pthread_join(cos->thread, NULL);
    printf("-----------------\n");
    pthread_join(ser->thread, NULL);
    printf("-----------------\n");
}
