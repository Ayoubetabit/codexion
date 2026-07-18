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
