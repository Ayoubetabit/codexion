/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:23:14 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 14:21:10 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	stop_and_join(t_sim *sim, int created)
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

static int	start_and_join(t_sim *sim, int created)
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

static int	start_routine(t_sim *sim)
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
		clean_up(sim, 3);
		fprintf(stderr, "Error\n");
		return (0);
	}
	clean_up(sim, 3);
}
