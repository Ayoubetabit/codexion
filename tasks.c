#include "codexion.h"


void compile(void *arg)
{
    t_coder     *coder;
    t_infos     *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    coder->last_compile = get_time_ms();
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is compiling\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->compile_time * 1000);
}

void refactor(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is refactoring\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->refactor_time * 1000);
}

void debug(void *arg)
{
    t_coder *coder;
    t_infos *infos;
    long long sim_start;

    coder = (t_coder *)arg;
    infos = coder->infos;
    sim_start = infos->sim_start_time;
    printf("%lld %d is debugging\n", get_time_ms() - sim_start, coder->id);
    usleep(infos->debug_time * 1000);
}
