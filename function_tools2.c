#include "codexion.h"


int sim_state(t_infos *infos)
{
    int     state;

    pthread_mutex_lock(&infos->sim_mutex);
    state = infos->simulation_state;
    pthread_mutex_unlock(&infos->sim_mutex);
    return(state);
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

