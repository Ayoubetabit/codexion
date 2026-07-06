#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>


typedef struct  s_infos{
    int compile_time;
    int refactor_time;
    int debug_time;
    long long	sim_start_time;
} t_infos;

typedef struct s_dongle{
    int id;
    float last_use;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} t_dongle;

typedef struct  s_coder{
    int id;
    pthread_t thread;
    t_dongle *dongle_left;
    t_dongle *dongle_right;
    t_infos *infos;
    int last_compile;
    int idx;
} t_coder;

typedef struct s_monitor{
    int id;
    pthread_t thread;
} t_monitor;

typedef struct s_sim{
    char ** parsed_arguments;
    t_coder ** coders;
    t_dongle ** dongles;
    t_monitor * monitor;
    t_infos * infos;
    int simulation_state;
} t_sim;



int     ft_atoi(char *str);
char    *ft_strip(char *str);
int     is_valid_nbr(char *nbr);
void    fill_data(int argc, char ** argv, t_sim ** simulation);
void    free_data(t_sim *sim);
long long	get_time_ms(void);
