#include "codexion.h"

// void * compile(void *arg)
// {
//     t_coder *coder;
//     t_infos *infos;
//     t_dongle *dongle_left;
//     t_dongle *dongle_right;

//     coder = (t_coder *)arg;
//     infos = coder->infos;
//     dongle_left = coder->dongle_left;
//     dongle_right = coder->dongle_right;
//     pthread_mutex_lock(dongle_left);
//     pthread_mutex_lock(dongle_right);
//     printf("the coder %d is compiling\n", coder->id);
//     usleep(infos->compile_time);
//     pthread_mutex_unlock(dongle_left);
//     pthread_mutex_unlock(dongle_right);
//     return (NULL);
// }

// void * refactor(void *arg)
// {
//     t_coder *coder;
//     t_infos *infos;

//     coder = (t_coder *)arg;
//     infos = coder->infos;
//     printf("the coder %d is refactoring\n", coder->id);
//     usleep(infos->refactor_time);
//     return (NULL);
// }

// void * debug(void *arg)
// {
//     t_coder *coder;
//     t_infos *infos;

//     coder = (t_coder *)arg;
//     infos = coder->infos;
//     printf("the coder %d is debugging\n", coder->id);
//     usleep(infos->debug_time);
//     return (NULL);
// }

void *  start_routine()
{
    return (NULL);
}

void * use_dongle()
{
    return (NULL);
}

// t_coder ** create_coders(int nbr)
// {
//     t_coder ** coders;

//     coders = (t_coder **)malloc(nbr * sizeof(t_coder *));
//     int i = 0;
//     while (i < nbr){
//         coders[i];
//     }
// }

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

int main(int argc, char **argv)
{
    int philos = 5;
    int starving_time = 50;

    if (pars_args(argc, argv) == 0)
        return (0);
    else
        printf("arguments are valid and ready");
    
}
