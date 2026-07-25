#include "codexion.h"


    // Time units work in factors of 1,000:

    // 1 second = 1,000 milliseconds (ms)

    // 1 millisecond = 1,000 microseconds (us)

    // 1 microsecond = 1,000 nanoseconds (ns)

    // Therefore, 1 second = 1,000,000,000 nanoseconds (1 billion, or 10^9).


// #include <errno.h>

int save_dongle(t_dongle *dongle, t_infos *infos)
{
    int             dg_coldown;
    int             res;
    struct timespec ts;

    pthread_mutex_lock(&dongle->mutex);

    if (dongle->relese_time == 0)
        dg_coldown = 0;
    else
        dg_coldown = infos->dongle_coldown - (get_time_ms() - dongle->relese_time);

    if (dg_coldown <= 0)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    deadline(&ts, dg_coldown);
    pthread_mutex_lock(&infos->sim_mutex);
    if (infos->simulation_state == 0)
    {
        pthread_mutex_unlock(&infos->sim_mutex);
        pthread_mutex_unlock(&dongle->mutex);
        return (1);
    }
    res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    pthread_mutex_unlock(&infos->sim_mutex); 
    pthread_mutex_unlock(&dongle->mutex);
    if (res == ETIMEDOUT)
        return (0);
    else
        return (1);
}


int take_dongles(t_coder *coder)
{
    t_dongle *first;
    t_dongle *second;
    long long sim_start;
    t_infos *infos;

    if (coder->id == 1)
    {
        first = coder->dongle_second;
        second = coder->dongle_first;
    }
    else
    {
        first = coder->dongle_first;
        second = coder->dongle_second;
    }
    infos = coder->infos;
    save_dongle(first, infos);
    save_dongle(second, infos);
    sim_start = infos->sim_start_time;
    if (!sim_state(infos))
        return (1);
    pthread_mutex_lock(&first->mutex);
    if (!sim_state(infos))
    {
        pthread_mutex_unlock(&first->mutex);
        return (1);
    }
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, first->id);
    pthread_mutex_unlock(&infos->print_mutex);
    pthread_mutex_lock(&second->mutex);
    if (!sim_state(infos))
    {
        pthread_mutex_unlock(&first->mutex);
        pthread_mutex_unlock(&second->mutex);
        return (1);
    }
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, second->id);
    pthread_mutex_unlock(&infos->print_mutex);
    return (0);
}


int relese_dongles(t_coder *coder)
{
    t_dongle *first;
    t_dongle *second;
    long long sim_start;
    t_infos *infos;


    first = coder->dongle_first;
    second = coder->dongle_second;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    first->relese_time = get_time_ms();
    pthread_mutex_unlock(&first->mutex);
    second->relese_time = get_time_ms();
    pthread_mutex_unlock(&second->mutex);
    return(0);
}


void *coder_routine(void *arg)
{
    int i;
    t_coder *coder; 

    coder = arg;
    i = 0;
    // printf("---------------------------%d\n", coder->infos->nbr_of_compiles);
    if (coder->id % 2 == 0)
    {
        smart_sleep((coder->infos->compile_time / 2), coder->infos);
        // printf("--------------\n");
    }
    while (i < coder->infos->nbr_of_compiles && sim_state(coder->infos))
    { 
        // printf("coder %d routine sim state -> %d\n", coder->id, coder->infos->simulation_state);
        if (take_dongles(coder))
            break;
        if (compile(coder))
        {
            relese_dongles(coder);
            break;
        }
        relese_dongles(coder);
        if(debug(coder))
            break;
        if (refactor(coder))
            break;
        pthread_mutex_lock(&coder->cmp_times_mutex);
        coder->compiling_times += 1;
        pthread_mutex_unlock(&coder->cmp_times_mutex);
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
        pthread_mutex_lock(&coders[i]->cmp_times_mutex);
        if (coders[i]->compiling_times == sim->infos->nbr_of_compiles)
        {
            pthread_mutex_unlock(&coders[i]->cmp_times_mutex);
            // printf("-------------------------------\n");
            i ++;
            l ++;
            continue;
        }
        else
        {
            pthread_mutex_unlock(&coders[i]->cmp_times_mutex);
            pthread_mutex_lock(&coders[i]->last_cmp_mutex);
            time_state = get_time_ms() - coders[i]->last_compile;
            pthread_mutex_unlock(&coders[i]->last_cmp_mutex);
            if (time_state >= sim->time_burnout)
            {
                pthread_mutex_lock(&sim->infos->sim_mutex);
                sim->infos->simulation_state = 0;
                pthread_cond_broadcast(&sim->infos->cond);
                pthread_mutex_unlock(&sim->infos->sim_mutex);
                pthread_mutex_lock(&sim->infos->print_mutex);
                printf("%lld %d burned out\n", get_time_ms() - sim->infos->sim_start_time, coders[i]->id);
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
    while (sim_state(sim->infos))
    {
        if (monitor_task(sim))
            break;
        usleep(300);
    }

    return (NULL);
}

void start_routine(t_sim *sim)
{
    int coder_nbr;
    int i;
    t_coder *coder;

    coder_nbr = ft_atoi(sim->parsed_arguments[1]);
    sim->infos->sim_start_time = get_time_ms();
    i = 0;
    while(i < coder_nbr)
    {
        coder = sim->coders[i];
        coder->infos = sim->infos;
        pthread_create(&coder->thread, NULL, coder_routine, coder);
        i++;
    }
    pthread_create(&sim->monitor->thread, NULL, monitor_routine, sim);
    pthread_join(sim->monitor->thread, NULL);
    i = 0;
    while(i < coder_nbr)
    {
        coder = sim->coders[i];
        pthread_join(coder->thread, NULL);
        i++;
    }
}

void cheack_leaks(void)
{
    system("leaks a.out");
}

int main(int argc, char **argv)
{
    t_sim * sim;

    sim = malloc(sizeof(t_sim));
    if (pars_args(argc, argv) == 0)
        return (0); 
    else
    {
        fill_data(argc, argv, &sim);
    }
    start_routine(sim);
    free_data(sim);
    // atexit(cheack_leaks);
}
