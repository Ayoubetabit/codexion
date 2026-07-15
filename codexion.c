#include "codexion.h"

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
    sim_start = infos->sim_start_time;
    if (!infos->simulation_state)
        return (1);
    pthread_mutex_lock(&first->mutex);
    if (!infos->simulation_state)
    {
        pthread_mutex_unlock(&first->mutex);
        return (1);
    }
    printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, first->id);
    pthread_mutex_lock(&second->mutex);
    if (!infos->simulation_state)
    {
        pthread_mutex_unlock(&first->mutex);
        pthread_mutex_unlock(&second->mutex);
        return (1);
    }
    printf("%lld %d has taken a dongle -%d \n", get_time_ms() - sim_start, coder->id, second->id);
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
    pthread_mutex_unlock(&first->mutex);
    if (infos->simulation_state)
        printf("%lld %d has relese a dongle -%d \n", get_time_ms() - sim_start, coder->id, first->id);
    pthread_mutex_unlock(&second->mutex);
    if (infos->simulation_state)
        printf("%lld %d has relese a dongle -%d \n", get_time_ms() - sim_start, coder->id, second->id);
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
        usleep((coder->infos->compile_time / 2) * 1000);
    while (i < coder->infos->nbr_of_compiles && coder->infos->simulation_state)
    { 
        // printf("coder %d routine sim state -> %d\n", coder->id, coder->infos->simulation_state);
        if (take_dongles(coder))
            break;
        if (compile(coder))
            break;
        if (relese_dongles(coder))
            break;
        if(debug(coder))
            break;
        if (refactor(coder))
            break;
        coder->compiling_times += 1;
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
        if (coders[i]->compiling_times == sim->infos->nbr_of_compiles)
        {
            i ++;
            l ++;
            continue;
        }
        else
        {
            time_state = get_time_ms() - coders[i]->last_compile;
            if (time_state >= sim->time_burnout && coders[i]->last_compile != 0)
            {
                sim->infos->simulation_state = 0;
                printf("%lld %d burned out\n", get_time_ms() - sim->infos->sim_start_time, coders[i]->id);
                break;
            }
        }
        i ++;
    }
    if (l == atoi(sim->parsed_arguments[1]))
        sim->infos->simulation_state = 0;
    return res;
}

void *monitor_routine(void *arg)
{
    t_sim *sim;

    sim = (t_sim *)arg;
    while (sim->infos->simulation_state)
    {
        if (monitor_task(sim))
            break;
        usleep(1000);
        // printf("sim state -> %d\n", sim->infos->simulation_state);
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
