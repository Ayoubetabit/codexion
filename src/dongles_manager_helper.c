/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager_helper.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:17:00 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 20:50:22 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongle_state(t_dongle *dongle)
{
	int	res;

	pthread_mutex_lock(&dongle->mutex);
	res = dongle->has_taken;
	pthread_mutex_unlock(&dongle->mutex);
	return (res);
}

void	request_dongle(t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->heap->mutex);
	add_node(coder, dongle);
	pthread_mutex_unlock(&dongle->heap->mutex);
}

void	lock_dongle(t_dongle *dongle, t_coder *coder)
{
	long long	sim_start;

	sim_start = coder->infos->sim_start_time;
	pthread_mutex_lock(&dongle->mutex);
	dongle->has_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	pthread_mutex_lock(&coder->infos->print_mutex);
	if (sim_state(coder->infos))
		printf("%lld %d has taken a dongle\n",
			get_time_ms() - sim_start, coder->id);
	pthread_mutex_unlock(&coder->infos->print_mutex);
}

void	unlock_dongle(t_dongle *dongle, t_infos *infos)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->has_taken = 0;
	dongle->time_ready = get_time_ms() + infos->dongle_coldown;
	pthread_mutex_unlock(&dongle->mutex);
}
