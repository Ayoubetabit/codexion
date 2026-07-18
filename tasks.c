#include "codexion.h"


int compile(void *arg)
{
    t_coder     *coder;
    t_infos     *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!coder->infos->simulation_state)
        return 1;
    sim_start = infos->sim_start_time;
    printf("%lld %d is compiling\n", get_time_ms() - sim_start, coder->id);
    smart_sleep(infos->compile_time, infos);
    coder->last_compile = get_time_ms();
    return (0);
}

int refactor(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    if (!coder->infos->simulation_state)
        return 1;
    sim_start = infos->sim_start_time;
    printf("%lld %d is refactoring\n", get_time_ms() - sim_start, coder->id);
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
    if (!coder->infos->simulation_state)
        return (1);
    sim_start = infos->sim_start_time;
    printf("%lld %d is debugging\n", get_time_ms() - sim_start, coder->id);
    smart_sleep(infos->debug_time, infos);
    return (0);
}
