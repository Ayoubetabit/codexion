/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:04 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 18:52:07 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


int wait_dongle_cooldown(t_dongle *dongle, t_infos *infos)
{
    long long       remaining;
    struct timespec ts;
    int             ret;
    long long       time_release;

    pthread_mutex_lock(&dongle->mutex);
    time_release  = dongle->relese_time;
    pthread_mutex_unlock(&dongle->mutex);
    if (time_release == 0)
    {
        
        return (1);
    }
    remaining = infos->dongle_coldown
              - (get_time_ms() - time_release);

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
    dongle->relese_time = get_time_ms();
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


int try_claim(t_dongle *d1, t_dongle *d2, t_coder *coder)
{
    t_dongle *first = d1;
    t_dongle *second = d2;

    if (first->id > second->id)
    {
        t_dongle *tmp = first;
        first = second;
        second = tmp;
    }

    pthread_mutex_lock(&first->heap->mutex);
    if (first->heap->nodes[0]->id != coder->id || dongle_state(first))
    {
        pthread_mutex_unlock(&first->heap->mutex);
        return (0);
    }
    pthread_mutex_lock(&second->heap->mutex);
    if (second->heap->nodes[0]->id != coder->id || dongle_state(second))
    {
        pthread_mutex_unlock(&first->heap->mutex);
        pthread_mutex_unlock(&second->heap->mutex);
        
        return (0);
    }
    if (!sim_start(coder->infos))
            return (0);
    lock_dongle(first, coder);
    lock_dongle(second, coder);
    pick_root(first->heap);
    pick_root(second->heap);
    pthread_mutex_unlock(&second->heap->mutex);
    pthread_mutex_unlock(&first->heap->mutex);
    
    return (1);
}

int take_dongles(t_coder *coder)
{
    int         d1_result;
    int         d2_result;

    d1_result = take_dongle(coder->dongle_first, coder);
    d2_result = take_dongle(coder->dongle_second, coder);
    if (d1_result == 0 || d2_result == 0)
        return (1);

    while (sim_state(coder->infos) && !try_claim(coder->dongle_first, coder->dongle_second, coder))
    {
        if (!sim_state(coder->infos))
            return (1);

        pthread_mutex_lock(&coder->dongle_first->heap->mutex);
        d1_result = coder->dongle_first->heap->nodes[0]->id;
        pthread_mutex_unlock(&coder->dongle_first->heap->mutex);
        pthread_mutex_lock(&coder->dongle_second->heap->mutex);
        d2_result = coder->dongle_second->heap->nodes[0]->id;
        pthread_mutex_unlock(&coder->dongle_second->heap->mutex);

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
        if (!sim_start(coder->infos))
            return (1);

        if (!wait_dongle_cooldown(coder->dongle_first, coder->infos)
            || !wait_dongle_cooldown(coder->dongle_second, coder->infos))
            return (0);
    }
    if (!sim_start(coder->infos))
            return (1);
    return (0);
}

