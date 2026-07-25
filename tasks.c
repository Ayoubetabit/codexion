#include "codexion.h"


// int busy_state(int time, t_infos *infos)
// {
//     struct timespec ts;


//     smart_sleep(, infos);
// }

int compile(void *arg)
{
    t_coder         *coder;
    t_infos         *infos;
    long long       sim_start;
    int             res;
    struct timespec ts;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!sim_state(infos))
        return 1;
    sim_start = infos->sim_start_time;
    pthread_mutex_lock(&coder->last_cmp_mutex);
    coder->last_compile = get_time_ms();
    pthread_mutex_unlock(&coder->last_cmp_mutex);
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d is compiling\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    deadline(&ts, infos->compile_time);
    pthread_mutex_lock(&infos->sim_mutex);
    res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    pthread_mutex_unlock(&infos->sim_mutex);
    if (res == 0)
    return (1);
    else
    return (0);
}



int refactor(void *arg)
{
    t_coder         *coder;
    t_infos         *infos;
    long long       sim_start;
    struct timespec ts;
    int             res;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!sim_state(infos))
        return 1;
    sim_start = infos->sim_start_time;
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d is refactoring\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    deadline(&ts, infos->refactor_time);
    pthread_mutex_lock(&infos->sim_mutex);
    res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    pthread_mutex_unlock(&infos->sim_mutex);
    if (res == 0)
    return (1);
    else
    return (0);
}

int debug(void *arg)
{
    t_coder         *coder;
    t_infos         *infos;
    long long       sim_start;
    struct timespec ts;
    int             res;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!sim_state(infos))
        return (1);
    sim_start = infos->sim_start_time;
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d is debugging\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    deadline(&ts, infos->debug_time);
    pthread_mutex_lock(&infos->sim_mutex);
    res = pthread_cond_timedwait(&infos->cond, &infos->sim_mutex, &ts);
    pthread_mutex_unlock(&infos->sim_mutex);
    if (res == 0)
    return (1);
    else
    return (0);
}
