/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/06 12:54:29 by atabit            #+#    #+#             */
/*   Updated: 2026/08/06 12:54:46 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"

void free_data(t_sim *sim)
{
    int i;
    int coder_nbr;

    i = 0;
    coder_nbr = atoi(sim->parsed_arguments[1]);
    free(sim->infos);
    free(sim->monitor);

    i = 0;
    while(i < coder_nbr)
    {
        pthread_mutex_destroy(&sim->dongles[i]->mutex);
        free(sim->dongles[i]);
        free(sim->coders[i]);
        i++;
    }
    free(sim->dongles);
    free(sim->coders);
    free(sim);
}

