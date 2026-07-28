#include "codexion.h"


int save_dongle(t_dongle *dongle, t_infos *infos)
{
    int             dg_coldown;
    int             res;
    struct timespec ts;

    pthread_mutex_lock(&dongle->mutex);

    if (dongle->relese_time == 0)
        dg_coldown = 0;
    else
        dg_coldown = infos->dongle_coldown - (get_time_ms() - dongle->relese_time);

    if (dg_coldown <= 0)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    deadline(&ts, dg_coldown);
    pthread_mutex_lock(&infos->sim_mutex);
    if (infos->simulation_state == 0)
    {
        pthread_mutex_unlock(&infos->sim_mutex);
        pthread_mutex_unlock(&dongle->mutex);
        return (1);
    }
    res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    pthread_mutex_unlock(&infos->sim_mutex); 
    pthread_mutex_unlock(&dongle->mutex);
    if (res == ETIMEDOUT)
        return (0);
    else
        return (1);
}


// int take_dongles(t_coder *coder)
// {
//     t_dongle *first;
//     t_dongle *second;
//     long long sim_start;
//     t_infos *infos;

//     if (coder->id == 1)
//     {
//         first = coder->dongle_second;
//         second = coder->dongle_first;
//     }
//     else
//     {
//         first = coder->dongle_first;
//         second = coder->dongle_second;
//     }
//     infos = coder->infos;
//     save_dongle(first, infos);
//     save_dongle(second, infos);
//     sim_start = infos->sim_start_time;
//     if (!sim_state(infos))
//         return (1);
//     pthread_mutex_lock(&first->mutex);
//     if (!sim_state(infos))
//     {
//         pthread_mutex_unlock(&first->mutex);
//         return (1);
//     }
//     pthread_mutex_lock(&infos->print_mutex);
//     printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, first->id);
//     pthread_mutex_unlock(&infos->print_mutex);
//     pthread_mutex_lock(&second->mutex);
//     if (!sim_state(infos))
//     {
//         pthread_mutex_unlock(&first->mutex);
//         pthread_mutex_unlock(&second->mutex);
//         return (1);
//     }
//     pthread_mutex_lock(&infos->print_mutex);
//     printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, second->id);
//     pthread_mutex_unlock(&infos->print_mutex);
//     return (0);
// }

int    request_dongle(t_dongle * dongle, t_coder *coder)
{
    int id;

    pthread_mutex_lock(&dongle->mutex);
    add_node(coder, dongle);
    pthread_mutex_unlock(&dongle->mutex);
    pthread_mutex_lock(&dongle->mutex);
    id = pick_root(dongle->heap)->id;
    pthread_mutex_unlock(&dongle->mutex);
    return (id);
}

int take_dongle(t_dongle * dongle)
{

    pthread_mutex_lock(&dongle->mutex);
    if (dongle->has_taken == 0)
        return (1);
    else
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
}

int take_dongles(t_coder *coder)
{
    t_dongle *first;
    t_dongle *second;

    first = coder->dongle_first;
    second = coder->dongle_second;
    printf("\n\n***************************>\n");
    printf("--> %d\n", request_dongle(first, coder));
    printf("--> %d\n", request_dongle(second, coder));
    printf("<***************************\n\n");
    return (0);
}

