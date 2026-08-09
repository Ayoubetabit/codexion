/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/06 12:54:29 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 08:37:07 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"

void free_allocations(t_sim *sim, int idx)
{

    pthread_mutex_destroy(&sim->dongles[idx]->mutex);
    if (sim->dongles[idx]->heap->nodes)
        free(sim->dongles[idx]->heap->nodes);
    if (sim->dongles[idx]->heap)
        free(sim->dongles[idx]->heap);
    if (sim->dongles[idx])
        free(sim->dongles[idx]);
    if (sim->coders[idx])
        free(sim->coders[idx]);
    idx++;
}


void clean_up(t_sim *sim)
{
    int i;
    int coder_nbr;

    i = 0;
    coder_nbr = atoi(sim->parsed_arguments[1]);
    pthread_mutex_destroy(&sim->infos->sim_mutex);
    pthread_mutex_destroy(&sim->infos->print_mutex);
    free(sim->infos);
    free(sim->monitor);
    i = 0;
    while(i < coder_nbr)
    {
        pthread_mutex_destroy(&sim->dongles[i]->mutex);
        pthread_mutex_destroy(&sim->dongles[i]->heap->mutex);
        pthread_mutex_destroy(&sim->coders[i]->mutex);
        pthread_mutex_destroy(&sim->dongles[i]->mutex);
        free_allocations(sim, i);
        i++;
    }
   
    free(sim->dongles);
    free(sim->coders);
    free(sim);
}

