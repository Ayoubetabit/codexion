#include "codexion.h"

void compile(void *arg)
{
    t_coder     *coder;
    t_infos     *infos;

    coder = (t_coder *)arg;
    infos = coder->infos;
    printf("the coder %d is compiling\n", coder->id);
    usleep(infos->compile_time);
}

void refactor(void *arg)
{
    t_coder *coder;
    t_infos *infos;

    coder = (t_coder *)arg;
    infos = coder->infos;
    printf("the coder %d is refactoring\n", coder->id);
    usleep(infos->refactor_time);
}

void debug(void *arg)
{
    t_coder *coder;
    t_infos *infos;

    coder = (t_coder *)arg;
    infos = coder->infos;
    printf("the coder %d is debugging\n", coder->id);
    usleep(infos->debug_time);
}

void take_dongles(t_coder *coder)
{
    t_dongle *d_left;
    t_dongle *d_right;

    d_left = coder->dongle_left;
    d_right = coder->dongle_right;
    pthread_mutex_lock(&d_left->mutex);
    pthread_mutex_lock(&d_right->mutex);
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

    printf("Coder %d started\n", coder->id);
    take_dongles(coder);
    compile(coder);
    relese_dongles(coder);
    refactor(coder);
    debug(coder);

    return (NULL);
}

void start_routine(t_sim *sim)
{
    int coder_nbr;
    int i;
    t_coder *coder;

    printf("|>start routine\n");
    coder_nbr = ft_atoi(sim->parsed_arguments[1]);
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

t_coder ** create_coders(int nbr, t_dongle **dongles)
{
    t_coder ** coders;

    coders = (t_coder **)malloc(nbr * sizeof(t_coder *));
    int i = 0;
    while (i < nbr){
        coders[i]=(t_coder *)malloc(sizeof(t_coder));
        coders[i]->id = i;
        coders[i]->dongle_left = dongles[i];
        if (i == 0)
            coders[i]->dongle_right = dongles[nbr - 1];

        else
            coders[i]->dongle_right = dongles[i - 1];
        i++;
    }
    return (coders);
}

t_dongle ** create_dong(int nbr)
{
    t_dongle ** dongles;

    dongles = (t_dongle **)malloc(nbr * sizeof(t_dongle *));
    int i = 0;
    while (i < nbr){
        dongles[i] = (t_dongle *)malloc(sizeof(t_dongle));
        dongles[i]->id = i;
        pthread_mutex_init(&dongles[i]->mutex, NULL);
        i++;
    }
    return (dongles);
}

void fill_data(int argc, char ** argv, t_sim ** simulation)
{   
    (*simulation)->dongles = create_dong(ft_atoi(argv[1]));
    (*simulation)->coders = create_coders(ft_atoi(argv[1]), (*simulation)->dongles);
    (*simulation)->monitor = malloc(sizeof(t_monitor));
    (*simulation)->infos = malloc(sizeof(t_infos));
    (*simulation)->infos->compile_time = ft_atoi(argv[3]);
    (*simulation)->infos->refactor_time = ft_atoi(argv[4]);
    (*simulation)->infos->debug_time = ft_atoi(argv[5]);
    (*simulation)->simulation_state = 1;
    (*simulation)->start_time = 0;
    (*simulation)->parsed_arguments = argv;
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

    sim = (t_sim *)malloc(sizeof(t_sim *));
    if (pars_args(argc, argv) == 0)
        return (0);
    else
    {
        fill_data(argc, argv, &sim);
    }
    start_routine(sim);
    free_data(sim);
    printf("end\n");
    // sleep(30);
    // atexit(cheack_leaks);
}
