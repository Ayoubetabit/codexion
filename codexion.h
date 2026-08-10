/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:12:35 by atabit            #+#    #+#             */
/*   Updated: 2026/08/10 10:32:06 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stddef.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <errno.h>
# include <stdlib.h>
# include <stdio.h>

typedef struct s_coder	t_coder;

typedef struct s_infos
{
	int				compile_time;
	int				refactor_time;
	int				debug_time;
	int				dongle_coldown;
	int				nbr_of_compiles;
	long long		sim_start_time;
	int				simulation_state;
	pthread_mutex_t	sim_mutex;
	pthread_mutex_t	print_mutex;
	pthread_cond_t	cond;
	int				heap_idx;
}	t_infos;

typedef struct s_heap
{
	t_coder			**nodes;
	pthread_mutex_t	mutex;
	int				current_size;
	int				schedular;
	int				capacity;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	long long		last_use;
	pthread_mutex_t	mutex;
	int				has_taken;
	long long		time_ready;
	t_heap			*heap;
}	t_dongle;

struct s_coder
{
	int				id;
	pthread_t		thread;
	t_dongle		*dongle_first;
	t_dongle		*dongle_second;
	t_infos			*infos;
	pthread_mutex_t	mutex;
	long long		last_compile;
	int				compiling_times;
	int				heap_idx;
};

typedef struct s_monitor
{
	int				id;
	pthread_t		thread;
	pthread_cond_t	cond;
}	t_monitor;

typedef struct s_sim
{
	char			**parsed_arguments;
	char			*scheduler;
	t_coder			**coders;
	t_dongle		**dongles;
	t_monitor		*monitor;
	t_infos			*infos;
	int				time_burnout;
}	t_sim;

char		*ft_strip(char *str);
int			is_valid_nbr(char *nbr);
t_sim		*fill_data(char **argv);
void		*heap_destroy(t_heap *heap);
void		*clean_up(t_sim *sim, int type_check);
long long	get_time_ms(void);
int			pars_args(int argc, char **argv);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
void		wait_until_ready(t_coder *coder);
void		set_last_cmp(t_coder **coders, int len);
t_coder		**create_coders(t_sim *sim, int nbr, t_dongle **dongles);
t_dongle	**create_dongles(int nbr, t_sim *sim);
int			compile(void *arg);
int			refactor(void *arg);
int			debug(void *arg);
void		smart_sleep(int time, t_infos *infos);
int			sim_state(t_infos *infos);
long long	sim_start(t_infos *infos);
int			dongle_state(t_dongle *dongle);
void		request_dongle(t_dongle *dongle, t_coder *coder);
void		lock_dongle(t_dongle *dongle, t_coder *coder);
void		unlock_dongle(t_dongle *dongle, t_infos *infos);
int			take_dongles(t_coder *coder);
void		release_dongles(t_coder *coder);
int			sched_compar(t_coder *el1, t_coder *el2, int sched);
void		heapify_down(t_heap *heap);
void		heapify_up(t_heap *heap);
int			add_node(t_coder *coder, t_dongle *dongle);
void		pop_node(t_heap *heap);
int			pick_root(t_heap *heap);
int			check_int_max(char *str);

#endif
