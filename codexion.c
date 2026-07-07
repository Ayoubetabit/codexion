#include "codexion.h"

void take_dongles(t_coder *coder)
{
    t_dongle *d_left;
    t_dongle *d_right;
    long long sim_start;

    d_left = coder->dongle_left;
    d_right = coder->dongle_right;
    sim_start = coder->infos->sim_start_time;
    pthread_mutex_lock(&d_left->mutex);
    printf("%lld %d has taken a dongle\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_lock(&d_right->mutex);
    printf("%lld %d has taken a dongle\n", get_time_ms() - sim_start, coder->id);
}
void relese_dongles(t_coder *coder)
{
    t_dongle *d_left;
    t_dongle *d_right;

    d_left = coder->dongle_left;
    d_right = coder->dongle_right;
    pthread_mutex_unlock(&d_left->mutex);
    pthread_mutex_unlock(&d_right->mutex);
}

void *coder_routine(void *arg)
{
    int nbr_of_compiles;
    int i;
    t_coder *coder; 

    coder = arg;
    i = 0;
    nbr_of_compiles = coder->infos->nbr_of_compiles;
    while (i < nbr_of_compiles)
    { 
        take_dongles(coder);
        compile(coder);
        // printf("--last compile = %lld\n", coder->last_compile);
        // exit(1);
        relese_dongles(coder);
        debug(coder);
        refactor(coder);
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

    i = 0;
    res = 0;
    coders = sim->coders;
    while (i < atoi(sim->parsed_arguments[1]))
    {
        if (coders[i]->compiling_times == sim->infos->nbr_of_compiles)
        {
            i ++;
            continue;
        }
        else
        {
            time_state = get_time_ms() - coders[i]->last_compile;
            printf("time state coder %d-->%lld\n", coders[i]->id, coders[i]->last_compile);
            if (time_state >= sim->time_burnout && coders[i]->last_compile != 0)
            {
                sim->simulation_state = 0;
                printf("%lld %d burned out\n", get_time_ms() - sim->infos->sim_start_time, coders[i]->id);
                break;
            }
        }
        i ++;
    }
    return res;
}

void *monitor_routine(void *arg)
{
    t_sim *sim;

    sim = (t_sim *)arg;
    while (sim->simulation_state)
    {
        if (monitor_task(sim))
            break;
        printf("sim state -> %d\n", sim->simulation_state);
        usleep(5000);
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
        printf("---------\n");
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
