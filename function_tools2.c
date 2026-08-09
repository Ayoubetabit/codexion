/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:22:41 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 10:22:52 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	sim_state(t_infos *infos)
{
	int	state;

	pthread_mutex_lock(&infos->sim_mutex);
	state = infos->simulation_state;
	if (state == 2)
		state = 0;
	pthread_mutex_unlock(&infos->sim_mutex);
	return (state);
}
