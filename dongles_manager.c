/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:04 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/06 19:53:56 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"


int     dongle_state(t_dongle *dongle)
{
    int     res;

    pthread_mutex_lock(&dongle->mutex);
    res = dongle->has_taken;
    pthread_mutex_unlock(&dongle->mutex);
    return (res);
}


void sleep_for_dongle(t_dongle *dongle, t_coder *coder, t_infos *infos)
{
    while (1)
    {
        if (!sim_state(infos))
            break;
        if (!dongle_state(dongle) && pick_root(dongle->heap) == coder->id)
            break;
        if (dongle->time_ready <= get_time_ms())
            break;
        usleep(100);
    }
}


int request_dongle(t_dongle * dongle, t_coder *coder)
{
    int id;

    pthread_mutex_lock(&dongle->heap->mutex);
    add_node(coder, dongle);
    pthread_mutex_unlock(&dongle->heap->mutex);
    return (pick_root(dongle->heap));
}


void    lock_dongle(t_dongle *dongle, t_coder *coder)
{
    long long sim_start;

    sim_start = coder->infos->sim_start_time;
    pthread_mutex_lock(&dongle->mutex);
    dongle->has_taken = 1;
    pthread_mutex_unlock(&dongle->mutex);
    pthread_mutex_lock(&coder->infos->print_mutex);
    if (sim_state(coder->infos))
        printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, dongle->id);
    pthread_mutex_unlock(&coder->infos->print_mutex);
}


void    unlock_dongle(t_dongle *dongle, t_infos *infos)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->has_taken = 0;
    dongle->time_ready = get_time_ms() + infos->dongle_coldown;
    pthread_mutex_unlock(&dongle->mutex);
}


void    release_dongles(t_coder *coder)
{
    unlock_dongle(coder->dongle_first, coder->infos);
    unlock_dongle(coder->dongle_second, coder->infos);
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
    if (first->heap->nodes[0]->id != coder->id || dongle_state(first) ||
        first->time_ready > get_time_ms())
    {
        pthread_mutex_unlock(&first->heap->mutex);
        return (0);
    }
    pthread_mutex_lock(&second->heap->mutex);
    if (second->heap->nodes[0]->id != coder->id || dongle_state(second) ||
        second->time_ready > get_time_ms())
    {
        pthread_mutex_unlock(&second->heap->mutex);
        pthread_mutex_unlock(&first->heap->mutex);
        return (0);
    }
    if (!sim_start(coder->infos))
    {
        pthread_mutex_unlock(&second->heap->mutex);
        pthread_mutex_unlock(&first->heap->mutex);
        return (1);
    }
    lock_dongle(first, coder);
    lock_dongle(second, coder);
    pop_node(first->heap);
    pop_node(second->heap);
    pthread_mutex_unlock(&second->heap->mutex);
    pthread_mutex_unlock(&first->heap->mutex);
    
    return (1);
}

int take_dongles(t_coder *coder)
{
    request_dongle(coder->dongle_first, coder);
    request_dongle(coder->dongle_second, coder);
    while (sim_state(coder->infos) &&
            !try_claim(coder->dongle_first, coder->dongle_second, coder))
    {
        // pthread_mutex_lock()
        // if ((dongle_state(coder->dongle_second) ||
        //     coder->id != pick_root(coder->dongle_second->heap)) ||
        //     coder->dongle_second->time_ready > get_time_ms())
        //     sleep_for_dongle(coder->dongle_second, coder, coder->infos);
        // else
        //     sleep_for_dongle(coder->dongle_first, coder, coder->infos);
        usleep(500);
    }
    if (!sim_state(coder->infos))
            return (0);

    return (1);
}

