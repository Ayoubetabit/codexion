/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:16:44 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/08 13:28:23 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"


t_coder ** create_coders(int nbr, t_dongle **dongles)
{
    t_coder ** coders;

    coders = (t_coder **)malloc((long)nbr * sizeof(t_coder *));
    if (!coders)
        return (NULL);
    int i = 0;
    while (i < nbr){
        coders[i]=(t_coder *)malloc(sizeof(t_coder));
        if (!coders[i])
            return (NULL);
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

t_dongle ** create_dongles(int nbr, t_sim * sim)
{
    t_dongle ** dongles;

    dongles = (t_dongle **)malloc((long)nbr * sizeof(t_dongle *));
    if (!dongles)
            return (NULL);
    int i = 0;
    while (i < nbr){
        dongles[i] = (t_dongle *)malloc(sizeof(t_dongle));
        if (!dongles[i])
            return (NULL);
        dongles[i]->id = i + 1;
        dongles[i]->time_ready = 0;
        dongles[i]->has_taken = 0;
        dongles[i]->heap = malloc(sizeof(t_heap));
        if (!dongles[i]->heap)
            return (NULL);
        dongles[i]->heap->current_size = 0;
        dongles[i]->heap->capacity = 2;
        pthread_mutex_init(&dongles[i]->mutex, NULL);
        dongles[i]->heap->nodes = malloc(sizeof(t_coder *) * dongles[i]->heap->capacity);
        if (!dongles[i]->heap->nodes)
            return (NULL);
        pthread_mutex_init(&dongles[i]->heap->mutex, NULL);
        dongles[i]->heap->nodes[0] = NULL;
        if (strcmp(ft_strip(sim->scheduler), "fifo") == 0)
        dongles[i]->heap->schedular = 0;
        if (strcmp(ft_strip(sim->scheduler), "edf") == 0)
        dongles[i]->heap->schedular = 1;
        i++;
    }
    return (dongles);
}

void fill_info(t_infos *infos, char **argv)
{
    infos->compile_time = atoi(argv[3]);
    infos->debug_time = atoi(argv[4]);
    infos->refactor_time = atoi(argv[5]);
    infos->nbr_of_compiles = atoi(argv[6]);
    infos->dongle_coldown = atoi(argv[7]);
    infos->simulation_state = 2;
}

int fill_simulation(t_sim *sim, char **argv)
{
    sim->scheduler = argv[8];
    sim->parsed_arguments = argv;
    sim->dongles = create_dongles(atoi(argv[1]), sim);
    if (!sim->dongles)
        return(0);
    sim->coders = create_coders(atoi(argv[1]), sim->dongles);
    if (!sim->coders)
        return(0);
    if (pthread_mutex_init(&sim->infos->sim_mutex, NULL) ||
    pthread_mutex_init(&sim->infos->print_mutex, NULL) ||
    pthread_cond_init(&sim->infos->cond, NULL) ||
    pthread_cond_init(&sim->monitor->cond, NULL))
        return (0);
    return (1);
}

t_sim *fill_data(char ** argv)
{
    t_sim * sim;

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
