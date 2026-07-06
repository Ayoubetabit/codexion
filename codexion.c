#include "codexion.h"

void compile(void *arg)
{
    t_coder     *coder;
    t_infos     *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is compiling\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->compile_time * 1000);
}

void refactor(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is refactoring\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->refactor_time * 1000);
}

void debug(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is debugging\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->debug_time * 1000);
}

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
    t_coder *coder = arg;

    take_dongles(coder);
    compile(coder);
    relese_dongles(coder);
    debug(coder);
    refactor(coder);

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
    i = 0;
    while(i < coder_nbr)
    {
        coder = sim->coders[i];
        pthread_join(coder->thread, NULL);
        i++;
    }
}


int pars_args(int argc, char **argv)
{
    if (argc != 9)
    {
        printf("invalid arguments number, required 8 arguments");
        return (0);
    }     
    if (strcmp(ft_strip(argv[8]), "edf") != 0 &&
        strcmp(ft_strip(argv[8]), "fifo") != 0)
    {
        printf("last argument (scheduler) must be 'edf' or 'fifo'");
        return (0);
    }
    argc -= 2;
    while (argc >= 1)
    {
        if (is_valid_nbr(argv[argc]) == 0)
        {
            printf("Invalid arguments: %s.\n it must be a positive integer.", argv[argc]);
            return (0);
        }
        argc --;
    }
    return (1);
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
