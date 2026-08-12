/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:20:45 by atabit            #+#    #+#             */
/*   Updated: 2026/08/12 22:40:51 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	fill_deadline(long long *deadline_1,
	long long *deadline_2, t_coder *c1, t_coder *c2)
{
	pthread_mutex_lock(&c1->mutex);
	*deadline_1 = (get_time_ms() - c1->last_compile) * -1;
	pthread_mutex_unlock(&c1->mutex);
	pthread_mutex_lock(&c2->mutex);
	*deadline_2 = (get_time_ms() - c2->last_compile) * -1;
	pthread_mutex_unlock(&c2->mutex);
}

static void	fill_coders_cpm(int *cmp_1,
	int *cmp_2, t_coder *c1, t_coder *c2)
{
	pthread_mutex_lock(&c1->mutex);
	*cmp_1 = c1->compiling_times;
	pthread_mutex_unlock(&c1->mutex);
	pthread_mutex_lock(&c2->mutex);
	*cmp_2 = c2->compiling_times;
	pthread_mutex_unlock(&c2->mutex);
}

static void	fill_coders_idx(int *idx_1,
	int *idx_2, t_coder *c1, t_coder *c2)
{
	pthread_mutex_lock(&c1->mutex);
	*idx_1 = c1->heap_idx;
	pthread_mutex_unlock(&c1->mutex);
	pthread_mutex_lock(&c2->mutex);
	*idx_2 = c2->heap_idx;
	pthread_mutex_unlock(&c2->mutex);
}

int	sched_compar(t_coder *el1, t_coder *el2, int sched)
{
	long long	deadline1;
	long long	deadline2;
	int			c1_var;
	int			c2_var;

	fill_deadline(&deadline1, &deadline2, el1, el2);
	if (sched)
	{
		if (deadline1 != deadline2)
			return (deadline1 > deadline2);
		fill_coders_cpm(&c1_var, &c2_var, el1, el2);
		if (c1_var != c2_var)
			return (c1_var > c2_var);
		return (el1->id > el2->id);
	}
	else
	{
		fill_coders_idx(&c1_var, &c2_var, el1, el2);
		return (c1_var > c2_var);
	}
}
