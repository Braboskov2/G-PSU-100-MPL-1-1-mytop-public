/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** system_parser
*/
#include "top.h"
#include "garbage_collector.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

system_info_t *init_system(int *error)
{
    top_time_t clock = {0, 0, 0, 0};
    top_time_t uptime = {0, 0, 0, 0};
    system_info_t *system = malloc(sizeof(system_info_t));

    if (!system || !error || *error < 0) {
        pretty_free(1, system);
        return NULL;
    }
    system->cpu_ticks = init_cpu_ticks(error);
    system->cpu_usage = NULL;
    system->current_time = clock;
    system->uptime = uptime;
    system->load_average = init_load(error);
    system->logged_users = 0;
    system->ram_usage = init_mem(error);
    system->swap_usage = init_mem(error);
    system->ram_display = MIB;
    system->tasks = init_tasks(error);
    return system;
}

void update_system(system_info_t **sys_info, int *error)
{
    double *buff = NULL;

    if (!sys_info || !error)
        return;
    update_clock(&(*sys_info)->current_time);
    update_uptime(&(*sys_info)->uptime, error);
    update_load(&(*sys_info)->load_average, error);
    update_mem(&(*sys_info)->ram_usage, error);
    update_swap(&(*sys_info)->swap_usage, error);
    update_tasks(&(*sys_info)->tasks, error);
    if (*error < 0)
        return;
    buff = (*sys_info)->cpu_usage;
    (*sys_info)->logged_users = (!file_count("/run/user/")) ? 0 :
        file_count("/run/user/") - 2;
    (*sys_info)->cpu_usage = update_cpu_ticks(&(*sys_info)->cpu_ticks, error);
    if (buff)
        pretty_free(1, buff);
}

void delete_system(system_info_t *sys)
{
    if (!sys)
        return;
    pretty_free(7, sys->cpu_usage, sys->load_average,
        sys->ram_usage, sys->swap_usage, sys->tasks, sys->cpu_ticks, sys);
}
