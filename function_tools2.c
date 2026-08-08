/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:34 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/08 09:45:48 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"


int sim_state(t_infos *infos)
{
    int     state;

    pthread_mutex_lock(&infos->sim_mutex);
    state = infos->simulation_state;
    if (state == 2)
        state = 0;
    pthread_mutex_unlock(&infos->sim_mutex);
    return(state);
}
