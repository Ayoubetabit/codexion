/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:15:59 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/07 10:20:37 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/



    // Time units work in factors of 1,000:

    // 1 second = 1,000 milliseconds (ms)

    // 1 millisecond = 1,000 microseconds (us)

    // 1 microsecond = 1,000 nanoseconds (ns)

    // Therefore, 1 second = 1,000,000,000 nanoseconds (1 billion, or 10^9).


#include "codexion.h"


void *coder_routine(void *arg)
{
    int i;
    t_coder *coder; 

    coder = arg;
    i = 0;
    pthread_mutex_lock(&coder->infos->sim_mutex);
    while (coder->infos->simulation_state == 0)
        pthread_cond_wait(&coder->infos->cond, &coder->infos->sim_mutex);
    pthread_mutex_unlock(&coder->infos->sim_mutex);
    pthread_mutex_lock(&coder->mutex);
    coder->last_compile = get_time_ms();
    pthread_mutex_unlock(&coder->mutex);
    if (coder->id % 2 == 0 && sim_state(coder->infos) == 1)
        smart_sleep(1, coder->infos);
    while (i < coder->infos->nbr_of_compiles && sim_state(coder->infos) == 1)
    { 
        if (!take_dongles(coder))
                break;
        if (!compile(coder))
        {
            release_dongles(coder);
            break;
        }
        release_dongles(coder);
        if(!debug(coder))
            break;
        if (!refactor(coder))
            break;
        // pthread_mutex_lock(&coder->infos->print_mutex);
        //         printf("%lld coder %d finish a cycle\n\n\n\n", get_time_ms() - sim_start(coder->infos), coder->id);
        // pthread_mutex_unlock(&coder->infos->print_mutex);
        pthread_mutex_lock(&coder->mutex);
        coder->compiling_times += 1;
        pthread_mutex_unlock(&coder->mutex);
        i++;
    }
    return (NULL);
}

int monitor_task(t_sim *sim)
{
    t_coder **coders;
    int i;
    long long time_state;
    int res;
    int l;
    i = 0;
    l = 0;
    res = 0;
    coders = sim->coders;
    while (i < atoi(sim->parsed_arguments[1]))
    {
        pthread_mutex_lock(&coders[i]->mutex);
        if (coders[i]->compiling_times == sim->infos->nbr_of_compiles)
        {
            pthread_mutex_unlock(&coders[i]->mutex);
            i ++;
            l ++;
            continue;
        }
        else
        {
            pthread_mutex_unlock(&coders[i]->mutex);
            pthread_mutex_lock(&coders[i]->mutex);
            time_state = get_time_ms() - coders[i]->last_compile;
            pthread_mutex_unlock(&coders[i]->mutex);
            
            if (time_state >= sim->time_burnout)
            {
                pthread_mutex_lock(&sim->infos->sim_mutex);
                sim->infos->simulation_state = 0;
                pthread_mutex_unlock(&sim->infos->sim_mutex);
                pthread_mutex_lock(&sim->infos->print_mutex);
                printf("%lld %d burned out\n\n\n\n", get_time_ms() - sim_start(sim->infos), coders[i]->id);
                pthread_mutex_unlock(&sim->infos->print_mutex);
                break;
            }
        }
        i ++;
    }
    if (l == atoi(sim->parsed_arguments[1]))
    {
        pthread_mutex_lock(&sim->infos->sim_mutex);
        sim->infos->simulation_state = 0;
        pthread_mutex_unlock(&sim->infos->sim_mutex);
    }
    return res;
}


void *monitor_routine(void *arg)
{
    t_sim *sim;

    sim = (t_sim *)arg;
    pthread_mutex_lock(&sim->infos->sim_mutex);
    while (sim->infos->simulation_state == 0)
        pthread_cond_wait(&sim->monitor->cond, &sim->infos->sim_mutex);
    pthread_mutex_unlock(&sim->infos->sim_mutex);
    while (sim_state(sim->infos))
    {
        if (monitor_task(sim))
            break;
        usleep(300);
    }

    return (NULL);
}

int start_routine(t_sim *sim)
{
    int coder_nbr;
    int i;
    t_coder *coder;

    i = 0;
    coder_nbr = atoi(sim->parsed_arguments[1]);
    
    while(i < coder_nbr)
    {
        coder = sim->coders[i];
        coder->infos = sim->infos;
        if (pthread_create(&coder->thread, NULL, coder_routine, coder))
        {
            pthread_mutex_lock(&sim->infos->sim_mutex);
            sim->infos->simulation_state = 2;
            pthread_cond_broadcast(&sim->infos->cond);
            pthread_mutex_unlock(&sim->infos->sim_mutex);
            i--;
            while (i >= 0)
            {
                coder = sim->coders[i];
                pthread_join(coder->thread, NULL);
                i --;
            }
            return (0);
        }
        i++;
    }
    if (pthread_create(&sim->monitor->thread, NULL, monitor_routine, sim))
    {
        pthread_mutex_lock(&sim->infos->sim_mutex);
        sim->infos->simulation_state = 2;
        pthread_cond_broadcast(&sim->infos->cond);
        pthread_mutex_unlock(&sim->infos->sim_mutex);
        i = 0;
        while(i < coder_nbr)
        {
            coder = sim->coders[i];
            pthread_join(coder->thread, NULL);
            
            i++;
        }
        return (0);
    }
    pthread_mutex_lock(&sim->infos->sim_mutex);
    sim->infos->simulation_state = 1;
    sim->infos->sim_start_time = get_time_ms();
    pthread_cond_broadcast(&sim->infos->cond);
    pthread_cond_broadcast(&sim->monitor->cond);
    pthread_mutex_unlock(&sim->infos->sim_mutex);
    pthread_join(sim->monitor->thread, NULL);
    i = 0;
    while(i < coder_nbr)
    {
        coder = sim->coders[i];
        pthread_join(coder->thread, NULL);
        i++;
    }
    return (1);
}


int main(int argc, char **argv)
{
    t_sim * sim;

    sim = malloc(sizeof(t_sim));
    if (!sim)
    {
        fprintf(stderr, "Error\n");
        return (0);
    }
    if (pars_args(argc, argv) == 0)
        return (0);
    else
    {
        if (!fill_data(argc, argv, &sim))
        {
            fprintf(stderr, "Error\n");
            return (0);
        }
    }
    if(!start_routine(sim))
    {
            fprintf(stderr, "Error\n");
            return (0);
    }
    free_data(sim);
    // atexit(cheack_leaks);
}
