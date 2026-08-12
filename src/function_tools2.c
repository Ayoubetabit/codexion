/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:22:41 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 18:25:09 by atabit           ###   ########.fr       */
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

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

void	smart_sleep(int time, t_infos *infos)
{
	long long	start;

	start = get_time_ms();
	while (get_time_ms() - start < time && sim_state(infos))
		usleep(100);
}

void	wait_until_ready(t_coder *coder)
{
	pthread_mutex_lock(&coder->infos->sim_mutex);
	while (coder->infos->simulation_state == 2)
		pthread_cond_wait(&coder->infos->cond, &coder->infos->sim_mutex);
	pthread_mutex_unlock(&coder->infos->sim_mutex);
	if (coder->id % 2 == 0 && sim_state(coder->infos))
		smart_sleep(1, coder->infos);
}

void	set_last_cmp(t_coder **coders, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		pthread_mutex_lock(&coders[i]->mutex);
		coders[i]->last_compile = get_time_ms();
		pthread_mutex_unlock(&coders[i]->mutex);
		i++;
	}
}
