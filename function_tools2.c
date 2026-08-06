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
