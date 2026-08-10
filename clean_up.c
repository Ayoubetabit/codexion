/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:24:13 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 10:36:00 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:24:13 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 10:02:19 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*heap_destroy(t_heap *heap)
{
	if (!heap)
		return (NULL);
	if (heap->nodes)
		free(heap->nodes);
	pthread_mutex_destroy(&heap->mutex);
	free(heap);
	return (NULL);
}

static void	dongle_destroy(t_dongle *dongle)
{
	if (!dongle)
		return ;
	if (dongle->heap)
		heap_destroy(dongle->heap);
	pthread_mutex_destroy(&dongle->mutex);
	free(dongle);
}

static void	coder_destroy(t_coder *coder)
{
	if (!coder)
		return ;
	pthread_mutex_destroy(&coder->mutex);
	free(coder);
}

static void	free_allocations(t_sim *sim, int idx, int type_check)
{
	if (type_check >= 2 && sim->dongles && sim->dongles[idx])
		dongle_destroy(sim->dongles[idx]);
	if (type_check >= 3 && sim->coders && sim->coders[idx])
		coder_destroy(sim->coders[idx]);
}

static void	destroy_sim(t_sim *sim)
{
	if (sim->infos)
		free(sim->infos);
	if (sim->monitor)
		free(sim->monitor);
	if (sim)
		free(sim);
}

void	*clean_up(t_sim *sim, int type_check)
{
	int		i;
	int		coder_nbr;

	coder_nbr = atoi(sim->parsed_arguments[1]);
	pthread_mutex_destroy(&sim->infos->sim_mutex);
	pthread_mutex_destroy(&sim->infos->print_mutex);
	i = 0;
	while (i < coder_nbr && type_check >= 2)
	{
		free_allocations(sim, i, type_check);
		i++;
	}
	if (type_check >= 2 && sim->dongles)
		free(sim->dongles);
	if (type_check >= 3 && sim->coders)
		free(sim->coders);
	if (type_check >= 1)
		destroy_sim(sim);
	return (NULL);
}
