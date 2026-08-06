/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:04 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/06 13:08:08 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"


int wait_dongle_cooldown(t_dongle *dongle, t_infos *infos)
{
    long long       remaining;
    int             ret;

    ret = 0;
    pthread_mutex_lock(&dongle->mutex);    
    if (dongle->relese_time == 0)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (1);
    }
    remaining = infos->dongle_coldown
              - (get_time_ms() - dongle->relese_time);
    pthread_mutex_unlock(&dongle->mutex);
    if (!sim_state(infos))
        return (0);
    if (remaining <= 0)
        return (1);
    smart_sleep(remaining, infos);
    if (!sim_state(infos))
        return (0);
    return (1);
}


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
    pthread_mutex_lock(&coder->infos->print_mutex);
    if (sim_state(coder->infos))
        printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, dongle->id);
    pthread_mutex_unlock(&coder->infos->print_mutex);
    pthread_mutex_unlock(&dongle->mutex);
    
}


void    unlock_dongle(t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->has_taken = 0;
    dongle->relese_time = get_time_ms();
    pthread_mutex_unlock(&dongle->mutex);
}


void    release_dongles(t_coder *coder)
{
    unlock_dongle(coder->dongle_first);
    unlock_dongle(coder->dongle_second);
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
    if(!wait_dongle_cooldown(coder->dongle_first, coder->infos) ||
        !wait_dongle_cooldown(coder->dongle_second, coder->infos))
                return (0);
    request_dongle(coder->dongle_first, coder);
    request_dongle(coder->dongle_second, coder);
    while (sim_state(coder->infos) &&
            !try_claim(coder->dongle_first, coder->dongle_second, coder))
    {
        if ((dongle_state(coder->dongle_second) ||
            coder->id != pick_root(coder->dongle_second->heap)))
            sleep_for_dongle(coder->dongle_second, coder, coder->infos);
        else
            sleep_for_dongle(coder->dongle_first, coder, coder->infos);
        if (!wait_dongle_cooldown(coder->dongle_first, coder->infos)
            || !wait_dongle_cooldown(coder->dongle_second, coder->infos))
            return (0);
    }
    if (!sim_state(coder->infos))
            return (0);

    return (1);
}

