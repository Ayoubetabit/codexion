/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:18:39 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 18:58:51 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_routine(void *arg)
{
	int		i;
	t_coder	*coder;

	coder = arg;
	i = 0;
	wait_until_ready(coder);
	while (coder->infos->nbr_of_compiles != 0 && sim_state(coder->infos))
	{
		if (!take_dongles(coder))
			break ;
		if (!compile(coder))
		{
			release_dongles(coder);
			break ;
		}
		release_dongles(coder);
		if (!debug(coder))
			break ;
		if (!refactor(coder))
			break ;
		pthread_mutex_lock(&coder->mutex);
		coder->compiling_times += 1;
		pthread_mutex_unlock(&coder->mutex);
	}
	return (NULL);
}

static int	burnout_checking(t_coder *coder, t_sim *sim)
{
	long long	time_state;

	pthread_mutex_lock(&coder->mutex);
	time_state = get_time_ms() - coder->last_compile;
	pthread_mutex_unlock(&coder->mutex);
	if (time_state >= sim->time_burnout)
	{
		pthread_mutex_lock(&sim->infos->sim_mutex);
		sim->infos->simulation_state = 0;
		pthread_mutex_unlock(&sim->infos->sim_mutex);
		pthread_mutex_lock(&sim->infos->print_mutex);
		printf("%lld %d burned out\n",
			get_time_ms() - sim_start(sim->infos),
			coder->id);
		pthread_mutex_unlock(&sim->infos->print_mutex);
		return (0);
	}
	return (1);
}

static int	process_tasks(t_coder *coder, t_sim *sim, int *i, int *l)
{
	pthread_mutex_lock(&coder->mutex);
	if (coder->compiling_times >= sim->infos->nbr_of_compiles)
	{
		pthread_mutex_unlock(&coder->mutex);
		(*i)++;
		(*l)++;
		return (1);
	}
	else
	{
		pthread_mutex_unlock(&coder->mutex);
		if (!burnout_checking(coder, sim))
			return (0);
	}
	(*i)++;
	return (2);
}

int	monitor_tasks(t_sim *sim)
{
	t_coder		**coders;
	int			i;
	int			res;
	int			l;
	int			process;

	i = 0;
	l = 0;
	res = 0;
	coders = sim->coders;
	while (i < atoi(sim->parsed_arguments[1]))
	{
		process = process_tasks(coders[i], sim, &i, &l);
		if (process == 1)
			continue ;
		else if (!process)
			break ;
	}
	if (l == atoi(sim->parsed_arguments[1]))
	{
		pthread_mutex_lock(&sim->infos->sim_mutex);
		sim->infos->simulation_state = 0;
		pthread_mutex_unlock(&sim->infos->sim_mutex);
	}
	return (res);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	pthread_mutex_lock(&sim->infos->sim_mutex);
	while (sim->infos->simulation_state == 2)
		pthread_cond_wait(&sim->monitor->cond, &sim->infos->sim_mutex);
	pthread_mutex_unlock(&sim->infos->sim_mutex);
	set_last_cmp(sim->coders, atoi(sim->parsed_arguments[1]));
	while (sim_state(sim->infos))
	{
		if (monitor_tasks(sim))
			break ;
		usleep(300);
	}
	return (NULL);
}
