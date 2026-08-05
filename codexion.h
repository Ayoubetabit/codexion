/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:16:30 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/02 18:16:59 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct s_coder t_coder;

typedef struct  s_infos{
    int             compile_time;
    int             refactor_time;
    int             debug_time;
    int             dongle_coldown;
    int             nbr_of_compiles;
    long long       sim_start_time;
    int             simulation_state;
    pthread_mutex_t sim_mutex;
    pthread_mutex_t print_mutex;
    pthread_cond_t  cond;
    int             heap_idx;
} t_infos;


typedef struct s_heap
{
    t_coder         **nodes;
    pthread_mutex_t mutex;
    int             current_size;
    int             schedular;
    int             capacity;
} t_heap;

typedef struct s_dongle{
    int             id;
    long long       last_use;
    pthread_mutex_t mutex;
    pthread_cond_t  cond;
    int             has_taken;
    long long       relese_time;
    t_heap          *heap;
} t_dongle;

struct  s_coder{
    int             id;
    pthread_t       thread;
    t_dongle        *dongle_first;
    t_dongle        *dongle_second;
    t_infos         *infos;
    pthread_mutex_t cmp_times_mutex;
    pthread_mutex_t last_cmp_mutex;
    long long       last_compile;
    int             compiling_times;
    int             heap_idx;
};

typedef struct s_monitor{
    int                 id;
    pthread_t           thread;
    pthread_cond_t   cond;
} t_monitor;

typedef struct s_sim{
    char                **parsed_arguments;
    char                *scheduler;
    t_coder             **coders;
    t_dongle            **dongles;
    t_monitor           *monitor;
    t_infos             *infos;
    int                 time_burnout;
} t_sim;


// printf("\033[31mError!\033[0m\n");
// printf("\033[32mSuccess!\033[0m\n");
// printf("\033[33mWarning!\033[0m\n");


int         ft_atoi(char *str);
char        *ft_strip(char *str);
int         is_valid_nbr(char *nbr);
int         fill_data(int argc, char ** argv, t_sim ** simulation);
void        free_data(t_sim *sim);
long long	get_time_ms(void);
int         pars_args(int argc, char **argv);
int         compile(void *arg);
int         refactor(void *arg);
int         debug(void *arg);
void        smart_sleep(int time, t_infos *infos);
int         sim_state(t_infos *infos);
long long   sim_start(t_infos *infos);
void        deadline(struct timespec *ts, int time_ms);
int         take_dongles(t_coder *coder);
void        release_dongles(t_coder *coder);
void        unlock_dongle(t_dongle *dongle);
void        heapify_down(t_heap *heap);
void        heapify_up(t_heap *heap);
int         add_node(t_coder *coder, t_dongle *dongle);
void        pop_node(t_heap *heap);
int         pick_root(t_heap *heap);
int check_int_max(char *str);
