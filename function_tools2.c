/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:34 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 18:47:59 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

// void wake_all(t_sim *sim)
// {
//     int     i;

//     i = 0;
//     while (i < atoi(sim->parsed_arguments[1]))
//     {
//         pthread_mutex_lock(&sim->dongles[i]->heap->mutex);
//         pthread_cond_broadcast(&sim->dongles[i]->cond);
//         pthread_mutex_unlock(&sim->dongles[i]->heap->mutex);
//         i++;
//     }
// }

