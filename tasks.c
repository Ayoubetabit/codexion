/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tasks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:18:01 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/07 10:18:51 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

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
    pthread_mutex_lock(&coder->mutex);
    coder->last_compile = get_time_ms();
    pthread_mutex_unlock(&coder->mutex);
    pthread_mutex_lock(&infos->print_mutex);
    if (sim_state(infos))
        printf("%lld %d is compiling\n", get_time_ms() - sim_start(infos), coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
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
    smart_sleep(infos->refactor_time, infos);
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
    smart_sleep(infos->debug_time, infos);
    if (!sim_state(infos))
        return (0);
    return (1);
}
