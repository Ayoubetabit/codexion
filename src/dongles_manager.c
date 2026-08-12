/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:23:06 by atabit            #+#    #+#             */
/*   Updated: 2026/08/12 22:36:24 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_dongles(t_coder *coder)
{
	unlock_dongle(coder->dongle_first, coder->infos);
	unlock_dongle(coder->dongle_second, coder->infos);
}

static int	verify_dongles(t_dongle *first, t_dongle *second, t_coder *coder)
{
	pthread_mutex_lock(&first->heap->mutex);
	if (first->heap->nodes[0]->id != coder->id || dongle_state(first)
		|| first->time_ready > get_time_ms())
	{
		pthread_mutex_unlock(&first->heap->mutex);
		return (0);
	}
	pthread_mutex_lock(&second->heap->mutex);
	if (second->heap->nodes[0]->id != coder->id || dongle_state(second)
		|| second->time_ready > get_time_ms())
	{
		pthread_mutex_unlock(&second->heap->mutex);
		pthread_mutex_unlock(&first->heap->mutex);
		return (0);
	}
	return (1);
}

static void	catch_dongles(t_dongle *first, t_dongle *second, t_coder *coder)
{
	lock_dongle(first, coder);
	lock_dongle(second, coder);
	pop_node(first->heap);
	pop_node(second->heap);
	pthread_mutex_unlock(&second->heap->mutex);
	pthread_mutex_unlock(&first->heap->mutex);
}

static int	try_claim(t_dongle *d1, t_dongle *d2, t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;
	t_dongle	*tmp;

	first = d1;
	second = d2;
	if (first->id > second->id)
	{
		tmp = first;
		first = second;
		second = tmp;
	}
	if (!verify_dongles(first, second, coder))
		return (0);
	if (!sim_state(coder->infos))
	{
		pthread_mutex_unlock(&second->heap->mutex);
		pthread_mutex_unlock(&first->heap->mutex);
		return (1);
	}
	catch_dongles(first, second, coder);
	return (1);
}

int	take_dongles(t_coder *coder)
{
	request_dongle(coder->dongle_first, coder);
	request_dongle(coder->dongle_second, coder);
	if (coder->dongle_first->id == coder->dongle_second->id)
	{
		lock_dongle(coder->dongle_first, coder);
		while (sim_state(coder->infos))
			usleep(500);
		return (0);
	}
	while (sim_state(coder->infos)
		&& !try_claim(coder->dongle_first, coder->dongle_second, coder))
		usleep(500);
	if (!sim_state(coder->infos))
		return (0);
	return (1);
}
