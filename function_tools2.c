#include "codexion.h"


int sim_state(t_infos *infos)
{
    pthread_mutex_lock(&infos->sim_mutex);
    // if (infos->simulation_state)
    // {
    //     pthread_mutex_unlock(&infos->sim_mutex);    
    //     return (1);
    // }
    // else
    // {
    //     pthread_mutex_unlock(&infos->sim_mutex);
    //     return (0);
    // }
    pthread_mutex_unlock(&infos->sim_mutex);
    return(infos->simulation_state);
}

void deadline(struct timespec *ts, int time_ms)
{
    clock_gettime(CLOCK_REALTIME, ts);
    ts->tv_sec += time_ms / 1000;
    ts->tv_nsec += (time_ms % 1000) * 1000000;
    if (ts->tv_nsec >= 1000000000)
    {
        ts->tv_nsec -= 1000000000;
        ts->tv_sec ++;
    }
}

