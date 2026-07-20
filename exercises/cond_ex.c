#include "start_data.h"

// void *worker_routine(void *arg)
// {
//     t_worker    *worker;
//     t_counter   *infos;
//     struct timespec ts;
//     int         ret;

//     worker = arg;
//     infos = worker->counter;
//     pthread_mutex_lock(&infos->mutex);
//     ret = pthread_cond_timedwait(&infos->cond, &infos->mutex, ts);

// }

int main(void)
{
    struct timespec ts;

    printf("%d", TIME_UTC);
}