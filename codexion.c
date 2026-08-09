/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:18:39 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 14:16:47 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wait_until_ready(t_coder *coder)
{
	pthread_mutex_lock(&coder->infos->sim_mutex);
	while (coder->infos->simulation_state == 2)
		pthread_cond_wait(&coder->infos->cond, &coder->infos->sim_mutex);
	pthread_mutex_unlock(&coder->infos->sim_mutex);
	if (coder->id % 2 == 0 && sim_state(coder->infos))
		smart_sleep(1, coder->infos);
}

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

int	burnout_checking(t_coder *coder, t_sim *sim)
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

int	process_tasks(t_coder *coder, t_sim *sim, int *i, int *l)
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

int	stop_and_join(t_sim *sim, int created)
{
	int			i;
	t_coder		*coder;

	pthread_mutex_lock(&sim->infos->sim_mutex);
	sim->infos->simulation_state = 0;
	pthread_cond_broadcast(&sim->infos->cond);
	pthread_mutex_unlock(&sim->infos->sim_mutex);
	i = 0;
	while (i < created)
	{
		coder = sim->coders[i];
		pthread_join(coder->thread, NULL);
		i++;
	}
	return (0);
}

int	start_and_join(t_sim *sim, int created)
{
	t_coder		*coder;
	int			i;

	pthread_mutex_lock(&sim->infos->sim_mutex);
	sim->infos->simulation_state = 1;
	sim->infos->sim_start_time = get_time_ms();
	pthread_cond_broadcast(&sim->infos->cond);
	pthread_cond_broadcast(&sim->monitor->cond);
	pthread_mutex_unlock(&sim->infos->sim_mutex);
	pthread_join(sim->monitor->thread, NULL);
	i = 0;
	while (i < created)
	{
		coder = sim->coders[i];
		pthread_join(coder->thread, NULL);
		i++;
	}
	return (1);
}

int	start_routine(t_sim *sim)
{
	int		coder_nbr;
	int		i;
	t_coder	*coder;

	i = 0;
	coder_nbr = atoi(sim->parsed_arguments[1]);
	while (i < coder_nbr)
	{
		coder = sim->coders[i];
		coder->infos = sim->infos;
		if (pthread_create(&coder->thread, NULL, coder_routine, coder))
			return (stop_and_join(sim, i));
		i++;
	}
	if (pthread_create(&sim->monitor->thread, NULL, monitor_routine, sim))
		return (stop_and_join(sim, i));
	return (start_and_join(sim, coder_nbr));
}

int	main(int argc, char **argv)
{
	t_sim	*sim;

	if (pars_args(argc, argv) == 0)
		return (0);
	else
	{
		sim = fill_data(argv);
		if (!sim)
		{
			fprintf(stderr, "Error\n");
			return (0);
		}
	}
	if (!start_routine(sim))
	{
		fprintf(stderr, "Error\n");
		return (0);
	}
	clean_up(sim);
}
