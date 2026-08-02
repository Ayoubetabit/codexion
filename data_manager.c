/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:16:44 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/02 18:23:00 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
        pthread_mutex_init(&coders[i]->cmp_times_mutex, NULL);
        pthread_mutex_init(&coders[i]->last_cmp_mutex, NULL);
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
        dongles[i]->relese_time = 0;
        dongles[i]->has_taken = 0;
        dongles[i]->heap = malloc(sizeof(t_heap));
        if (!dongles[i]->heap)
            return (NULL);
        dongles[i]->heap->current_size = 0;
        dongles[i]->heap->capacity = 2;
        pthread_mutex_init(&dongles[i]->mutex, NULL);
        pthread_cond_init(&dongles[i]->cond, NULL);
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

int fill_data(int argc, char ** argv, t_sim ** simulation)
{   
    (*simulation)->time_burnout = atoi(argv[2]);
    (*simulation)->monitor = malloc(sizeof(t_monitor));
    (*simulation)->infos = malloc(sizeof(t_infos));
    if (!(*simulation)->monitor || !(*simulation)->infos)
        return (0);
    (*simulation)->infos->compile_time = atoi(argv[3]);
    (*simulation)->infos->debug_time = atoi(argv[4]);
    (*simulation)->infos->refactor_time = atoi(argv[5]);
    (*simulation)->infos->nbr_of_compiles = atoi(argv[6]);
    (*simulation)->infos->dongle_coldown = atoi(argv[7]);
    (*simulation)->scheduler = argv[8];
    (*simulation)->parsed_arguments = argv;
    (*simulation)->dongles = create_dongles(atoi(argv[1]), (*simulation));
    if (!(*simulation)->dongles)
        return(0);
    (*simulation)->coders = create_coders(atoi(argv[1]), (*simulation)->dongles);
    if (!(*simulation)->coders)
        return(0);
    pthread_mutex_init(&(*simulation)->infos->sim_mutex, NULL);
    pthread_mutex_init(&(*simulation)->infos->print_mutex, NULL);
    pthread_cond_init(&(*simulation)->infos->cond, NULL);
    pthread_cond_init(&(*simulation)->monitor->cond, NULL);
    return (1);
}

void free_data(t_sim *sim)
{
    int i;
    int coder_nbr;

    i = 0;
    coder_nbr = ft_atoi(sim->parsed_arguments[1]);
    free(sim->infos);
    free(sim->monitor);

    i = 0;
    while(i < coder_nbr)
    {
        pthread_mutex_destroy(&sim->dongles[i]->mutex);
        free(sim->dongles[i]);
        free(sim->coders[i]);
        i++;
    }
    free(sim->dongles);
    free(sim->coders);
    free(sim);
}