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
    deadline(&ts, remaining);
    pthread_mutex_lock(&infos->sim_mutex);
    if (infos->simulation_state)
        ret = pthread_cond_timedwait(&infos->cond,
                                    &infos->sim_mutex,
                                    &ts);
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


void    unlock_dongle(t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->has_taken = 0;
    dongle->relese_time = get_time_ms();
    pthread_cond_broadcast(&dongle->cond);
    pthread_mutex_unlock(&dongle->mutex);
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


// int try_claim(t_dongle *d1, t_dongle *d2, t_coder *coder)
// {
//     t_dongle *first = d1;
//     t_dongle *second = d2;

//     if (first->id > second->id)
//     {
//         t_dongle *tmp = first;
//         first = second;
//         second = tmp;
//     }

//     if (pick_root(first->heap) != coder->id || dongle_state(first))
//         return (0);
//     if (pick_root(second->heap) != coder->id || dongle_state(second))
//         return (0);
//     if (!sim_state(coder->infos))
//         return (1);
//     lock_dongle(first, coder);
//     lock_dongle(second, coder);
//     pop_node(first->heap);
//     pop_node(second->heap);
//     return (1);
// }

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
            return (1);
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
        {
                pthread_mutex_lock(&coder->infos->print_mutex);
                    printf("\033[31mwait_dongle_cooldown top fail c%d\033[0m\n", coder->id);
                pthread_mutex_unlock(&coder->infos->print_mutex);
                return (0);}
    request_dongle(coder->dongle_first, coder);
    request_dongle(coder->dongle_second, coder);
    while (sim_state(coder->infos) &&
            !try_claim(coder->dongle_first, coder->dongle_second, coder))
    {
        if ((dongle_state(coder->dongle_second) ||
            coder->id != pick_root(coder->dongle_second->heap)))
        {
            pthread_mutex_lock(&coder->dongle_second->mutex);
            if (sim_state(coder->infos))
                pthread_cond_wait(&coder->dongle_second->cond, &coder->dongle_second->mutex);
            pthread_mutex_unlock(&coder->dongle_second->mutex);
        }
        else
        {
            pthread_mutex_lock(&coder->dongle_first->mutex);
            if (sim_state(coder->infos))
                pthread_cond_wait(&coder->dongle_first->cond, &coder->dongle_first->mutex);
            pthread_mutex_unlock(&coder->dongle_first->mutex);
        }
        if (!wait_dongle_cooldown(coder->dongle_first, coder->infos)
            || !wait_dongle_cooldown(coder->dongle_second, coder->infos))
            {
                 pthread_mutex_lock(&coder->infos->print_mutex);
                    printf("\033[31mdongle waiting cooldown fail c%d\033[0m\n", coder->id);
                pthread_mutex_unlock(&coder->infos->print_mutex);
                return (0);}
    }
    if (!sim_state(coder->infos))
        {
                pthread_mutex_lock(&coder->infos->print_mutex);
                printf("\033[31mtake dongles fail c%d\033[0m\n", coder->id);
                pthread_mutex_unlock(&coder->infos->print_mutex);
            return (0);}
    return (1);
}

