#include "codexion.h"


// int busy_state(int time, t_infos *infos)
// {
//     struct timespec ts;


//     smart_sleep(, infos);
// }

int compile(void *arg)
{
    t_coder     *coder;
    t_infos     *infos;
    long long sim_start;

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
    smart_sleep(infos->compile_time, infos);
    return (0);
}



int refactor(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!sim_state(infos))
        return 1;
    sim_start = infos->sim_start_time;
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d is refactoring\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    smart_sleep(infos->refactor_time, infos);
    return (0);
}

int debug(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!sim_state(infos))
        return (1);
    sim_start = infos->sim_start_time;
    pthread_mutex_lock(&infos->print_mutex);
    printf("%lld %d is debugging\n", get_time_ms() - sim_start, coder->id);
    pthread_mutex_unlock(&infos->print_mutex);
    smart_sleep(infos->debug_time, infos);
    return (0);
}
