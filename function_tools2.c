#include "codexion.h"


int sim_state(t_infos *infos)
{
    pthread_mutex_lock(&infos->sim_mutex);
    if (infos->simulation_state)
    {
        pthread_mutex_unlock(&infos->sim_mutex);    
        return (1);
    }
    else
    {
        pthread_mutex_unlock(&infos->sim_mutex);
        return (0);
    }
}


// void	make_timeout(struct timespec *ts, int ms)
// {
// 	clock_gettime(CLOCK_REALTIME, ts);

// 	ts->tv_sec += ms / 1000;
// 	ts->tv_nsec += (ms % 1000) * 1000000L;

// 	if (ts->tv_nsec >= 1000000000L)
// 	{
// 		ts->tv_sec++;
// 		ts->tv_nsec -= 1000000000L;
// 	}
// }
