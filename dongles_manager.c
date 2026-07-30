#include "codexion.h"


int wait_dongle_cooldown(t_dongle *dongle, t_infos *infos)
{
    long long       remaining;
    struct timespec ts;
    int             ret;

    if (dongle->relese_time == 0)
        return (1);

    remaining = infos->dongle_coldown
              - (get_time_ms() - dongle->relese_time);

    if (remaining <= 0)
        return (1);

    deadline(&ts, remaining);

    pthread_mutex_lock(&infos->sim_mutex);

    if (infos->simulation_state == 0)
    {
        pthread_mutex_unlock(&infos->sim_mutex);
        return (0);
    }

    ret = pthread_cond_timedwait(&infos->cond,
                                 &infos->sim_mutex,
                                 &ts);

    if (infos->simulation_state == 0)
    {
        pthread_mutex_unlock(&infos->sim_mutex);
        return (0);
    }

    pthread_mutex_unlock(&infos->sim_mutex);

    if (ret == ETIMEDOUT)
        return (1);

    return (0);
}



int request_dongle(t_dongle * dongle, t_coder *coder)
{
    int id;

    pthread_mutex_lock(&dongle->heap->mutex);
    add_node(coder, dongle);
    
    id = dongle->heap->nodes[0]->id;
    pthread_mutex_unlock(&dongle->heap->mutex);
    return (id);
}


void    lock_dongle(t_dongle *dongle, t_coder *coder)
{
    long long sim_start;

    sim_start = coder->infos->sim_start_time;
    pthread_mutex_lock(&dongle->mutex);
    // printf("before lock: dongle %d taken=%d by coder %d\n",
        // dongle->id,
        // dongle->has_taken,
        // coder->id);

    dongle->has_taken = 1;
    pthread_mutex_unlock(&dongle->mutex);
    pthread_mutex_lock(&coder->infos->print_mutex);
    printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, dongle->id);
    pthread_mutex_unlock(&coder->infos->print_mutex);
}


void    unlock_dongle(t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->has_taken = 0;
    pthread_cond_broadcast(&dongle->cond);
    pthread_mutex_unlock(&dongle->mutex);
}


int take_dongle(t_dongle *dongle, t_coder *coder)
{
    int     result;

    if(!wait_dongle_cooldown(dongle, coder->infos))
        return (0);
    result = request_dongle(dongle, coder);
    return result;
}

void    release_dongles(t_coder *coder)
{
    unlock_dongle(coder->dongle_first);
    unlock_dongle(coder->dongle_second);
}


int     dongle_state(t_dongle *dongle)
{
    int     res;

    pthread_mutex_lock(&dongle->mutex);
    res = dongle->has_taken;
    pthread_mutex_unlock(&dongle->mutex);
    return (res);
}


int take_dongles(t_coder *coder)
{
    int         d1_result;
    int         d2_result;

    d1_result = take_dongle(coder->dongle_first, coder);
    d2_result = take_dongle(coder->dongle_second, coder);
    if (d1_result == 0 || d2_result == 0)
        return (1);
    while (d1_result != d2_result || dongle_state(coder->dongle_first) || dongle_state(coder->dongle_second))
    {
        if (!sim_state(coder->infos))
            return (1);
        if (dongle_state(coder->dongle_first) || dongle_state(coder->dongle_second) || d1_result != d2_result)
        {
            if (dongle_state(coder->dongle_second) || coder->id != d2_result)
            {
                pthread_mutex_lock(&coder->dongle_second->mutex);
                pthread_cond_wait(&coder->dongle_second->cond, &coder->dongle_second->mutex);
                pthread_mutex_unlock(&coder->dongle_second->mutex);
            }
            else
            {
                pthread_mutex_lock(&coder->dongle_first->mutex);
                pthread_cond_wait(&coder->dongle_first->cond, &coder->dongle_first->mutex);
                pthread_mutex_unlock(&coder->dongle_first->mutex);
            }
        }
        pthread_mutex_lock(&coder->dongle_first->heap->mutex);
        d1_result = coder->dongle_first->heap->nodes[0]->id;
        pthread_mutex_unlock(&coder->dongle_first->heap->mutex);
        pthread_mutex_lock(&coder->dongle_second->heap->mutex);
        d2_result = coder->dongle_second->heap->nodes[0]->id;
        pthread_mutex_unlock(&coder->dongle_second->heap->mutex);
        if(!wait_dongle_cooldown(coder->dongle_first, coder->infos) || !wait_dongle_cooldown(coder->dongle_second, coder->infos))
        return (0);
    }
    pthread_mutex_lock(&coder->dongle_first->heap->mutex);
    pick_root(coder->dongle_first->heap);
    pthread_mutex_unlock(&coder->dongle_first->heap->mutex);
    pthread_mutex_lock(&coder->dongle_second->heap->mutex);
    pick_root(coder->dongle_second->heap);
    pthread_mutex_unlock(&coder->dongle_second->heap->mutex);
    lock_dongle(coder->dongle_first, coder);
    lock_dongle(coder->dongle_second, coder);
    return (0);
}

