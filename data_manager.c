/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:21:46 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 10:30:27 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	fill_info(t_infos *infos, char **argv)
{
	infos->compile_time = atoi(argv[3]);
	infos->debug_time = atoi(argv[4]);
	infos->refactor_time = atoi(argv[5]);
	infos->nbr_of_compiles = atoi(argv[6]);
	infos->dongle_coldown = atoi(argv[7]);
	infos->simulation_state = 2;
}

static int	fill_simulation(t_sim *sim, char **argv)
{
	sim->scheduler = argv[8];
	sim->parsed_arguments = argv;
	sim->dongles = create_dongles(atoi(argv[1]), sim);
	if (!sim->dongles)
		return (0);
	sim->coders = create_coders(sim, atoi(argv[1]), sim->dongles);
	if (!sim->coders)
		return (0);
	if (pthread_mutex_init(&sim->infos->sim_mutex, NULL)
		|| pthread_mutex_init(&sim->infos->print_mutex, NULL)
		|| pthread_cond_init(&sim->infos->cond, NULL)
		|| pthread_cond_init(&sim->monitor->cond, NULL))
		{
			clean_up(sim, 3);
			return (0);
		}
	return (1);
}

t_sim	*fill_data(char **argv)
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	if (!sim)
	{
		fprintf(stderr, "Error\n");
		return (0);
	}
	sim->time_burnout = atoi(argv[2]);
	sim->monitor = malloc(sizeof(t_monitor));
	sim->infos = malloc(sizeof(t_infos));
	if (!sim->monitor || !sim->infos)
		return (0);
	fill_info(sim->infos, argv);
	if (!fill_simulation(sim, argv))
		return (0);
	return (sim);
}
