/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_elements.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:15:07 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 10:31:30 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_heap	*heap_init(t_sim *sim)
{
	t_heap	*heap;
	char	*sched;

	heap = malloc(sizeof(t_heap));
	if (!heap)
		return (NULL);
	heap->current_size = 0;
	heap->capacity = 2;
	heap->nodes = malloc(sizeof(t_coder *)
			* heap->capacity);
	if (!heap->nodes)
		return (heap_destroy(heap));
	pthread_mutex_init(&heap->mutex, NULL);
	heap->nodes[0] = NULL;
	sched = ft_strip(sim->scheduler);
	if (strcmp(sched, "fifo") == 0)
		heap->schedular = 0;
	if (strcmp(sched, "edf") == 0)
		heap->schedular = 1;
	free(sched);
	return (heap);
}

t_coder	**create_coders(t_sim *sim, int nbr, t_dongle **dongles)
{
	t_coder	**coders;
	int		i;

	coders = (t_coder **)malloc((long)nbr * sizeof(t_coder *));
	if (!coders)
		return (clean_up(sim, 2));
	i = 0;
	while (i < nbr)
	{
		coders[i] = (t_coder *)malloc(sizeof(t_coder));
		if (!coders[i])
			return (clean_up(sim, 2));
		coders[i]->id = i + 1;
		coders[i]->compiling_times = 0;
		coders[i]->last_compile = get_time_ms();
		pthread_mutex_init(&coders[i]->mutex, NULL);
		if (i == 0)
			coders[i]->dongle_first = dongles[nbr - 1];
		else
			coders[i]->dongle_first = dongles[i - 1];
		coders[i]->dongle_second = dongles[i];
		i++;
	}
	return (coders);
}

t_dongle	**create_dongles(int nbr, t_sim *sim)
{
	t_dongle	**dongles;
	int			i;

	dongles = (t_dongle **)malloc((long)nbr * sizeof(t_dongle *));
	if (!dongles)
		return (clean_up(sim, 1));
	i = 0;
	while (i < nbr)
	{
		dongles[i] = (t_dongle *)malloc(sizeof(t_dongle));
		if (!dongles[i])
		{
			free(dongles);
			return (clean_up(sim, 1));
		}
		dongles[i]->id = i + 1;
		dongles[i]->time_ready = 0;
		dongles[i]->has_taken = 0;
		dongles[i]->heap = heap_init(sim);
		if (!dongles[i]->heap)
			return (clean_up(sim, 2));
		pthread_mutex_init(&dongles[i]->mutex, NULL);
		i++;
	}
	return (dongles);
}
