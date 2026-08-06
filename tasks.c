/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tasks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:18:01 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 18:41:27 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


long long   sim_start(t_infos *infos)
{
    long long   time;
    pthread_mutex_lock(&infos->sim_mutex);
    time = infos->sim_start_time;
    pthread_mutex_unlock(&infos->sim_mutex);
    return (time);
}

int compile(void *arg)
{
    t_coder         *coder;
    t_infos         *infos;
    int             res;
    struct timespec ts;

    coder = (t_coder *)arg;
    infos = coder->infos;
    res = 0;
    if (!sim_state(infos))
        return (0);
    pthread_mutex_lock(&coder->last_cmp_mutex);
    coder->last_compile = get_time_ms();
    pthread_mutex_unlock(&coder->last_cmp_mutex);
    pthread_mutex_lock(&infos->print_mutex);
    if (sim_state(infos))
        printf("%lld %d is compiling\n", get_time_ms() - sim_start(infos), coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    // deadline(&ts, infos->compile_time);
    // pthread_mutex_lock(&infos->sim_mutex);
    // if (infos->simulation_state)
    //     res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    // pthread_mutex_unlock(&infos->sim_mutex);
    // if (res == 0)
    //     return (0);
    // else
    smart_sleep(infos->compile_time, infos);
    if (!sim_state(infos))
        return (0);
    return (1);
}



int refactor(void *arg)
{
    t_coder         *coder;
    t_infos         *infos;
    struct timespec ts;
    int             res;

    coder = (t_coder *)arg;
    res = 0;
    infos = coder->infos;
    if (!sim_state(infos))
        return (0);
    pthread_mutex_lock(&infos->print_mutex);
    if (sim_state(infos))
        printf("%lld %d is refactoring\n", get_time_ms() - sim_start(infos), coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    // deadline(&ts, infos->refactor_time);
    // pthread_mutex_lock(&infos->sim_mutex);
    // c
    //     res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    // pthread_mutex_unlock(&infos->sim_mutex);
    smart_sleep(infos->refactor_time, infos);
    // if (res == 0)
    //     return (0);
    // else
    if (!sim_state(infos))
        return (0);
    return (1);
}

int debug(void *arg)
{
    t_coder             *coder;
    t_infos             *infos;
    struct timespec     ts;
    int                 res;

    coder = (t_coder *)arg;
    infos = coder->infos;
    res = 0;
    if (!sim_state(infos))
        return (0);
    pthread_mutex_lock(&infos->print_mutex);
    if (sim_state(infos))
        printf("%lld %d is debugging\n", get_time_ms() - sim_start(infos), coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    // deadline(&ts, infos->debug_time);
    // pthread_mutex_lock(&infos->sim_mutex);
    // if (infos->simulation_state)
    //     res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    // pthread_mutex_unlock(&infos->sim_mutex);
    // if (res == 0)
    //     return (0);
    // else
    smart_sleep(infos->debug_time, infos);
    if (!sim_state(infos))
        return (0);
    return (1);
}
