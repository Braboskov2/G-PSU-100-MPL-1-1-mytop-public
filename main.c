/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** main
*/
#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

static void test_user_functions(int *error)
{
    int size = 0;
    process_info_t **process = init_processes(error, &size);

    for (int i = 0; i < size; i++)
        if (process[i] && *error >= 0) {
            printf("%ld\n", process[i]->pid);
            printf("%u\n", process[i]->owneruid);
            printf("%s\n", process[i]->pname);
            printf("%c\n", process[i]->process_status);
            printf("%lld %lld %lld\n", process[i]->resident_memory,
                process[i]->shared_memory,
                process[i]->virtual_memory);
            printf("%ld %ld\n", process[i]->nice_value, process[i]->priority);
        }
}

static void test_cpu(int *error)
{
    double *feur;
    long long *snap = init_cpu_ticks(error);

    printf("Total ticks : %lld - Idle ticks : %lld\n", snap[0], snap[4]);
    usleep(200000);
    feur = update_cpu_ticks(&snap, error);
    printf("Total ticks : %lld - Idle ticks : %lld\n", snap[0], snap[4]);
    printf("Idle usage : %.2lf%% - Current usage : %.2lf%%\n",
        feur[3], 100.0 - feur[3]);
    pretty_free(2, feur, snap);
}

static void test_mem(int *error)
{
    long long *mem = init_mem(error);
    long long *swap = init_mem(error);

    update_mem(&mem, error);
    update_swap(&swap, error);
    printf("Tot : %lld | free : %lld | used : %lld | "
        "Buff/Cached : %lld\n", mem[0], mem[1], mem[2], mem[3]);
    printf("Tot : %lld | free : %lld | used : %lld | "
        "avail mem : %lld\n", swap[0], swap[1], swap[2], swap[3]);
    pretty_free(2, mem, swap);
}

static void tests(int *error)
{
    unsigned int *tasks = init_tasks(error);
    double *load = init_load(error);
    top_time_t time = {0, 0, 0, 0};

    printf("Active users : %d\n", get_active_users(error));
    update_clock(&time);
    printf("Clock : %d:%d:%d\n", time.hour, time.min, time.sec);
    update_uptime(&time, error);
    printf("Uptime : %d:%d:%d\n", time.hour, time.min, time.sec);
    printf("%d\n", file_count("/proc/"));
    update_tasks(&tasks, error);
    printf("Tasks : %u tot, %u - %u - %u - %u - %u\n", tasks[0], tasks[1],
        tasks[2], tasks[3], tasks[4], tasks[5]);
    update_load(&load, error);
    printf("load : %lf, %lf, %lf\n", load[0], load[1], load[2]);
    test_cpu(error);
    test_mem(error);
    test_user_functions(error);
    pretty_free(2, tasks, load);
}

int main(int ac, char **av)
{
    top_flags_t flags = {3.0, -1, 0};
    int error = 0;

    if (ac == 2 && !strcmp(av[1], "-h"))
        return handle_h_flag();
    if ((ac - 1) % 2 != 0)
        return log_error("Wrong arguments passed, use -h for more info\n");
    if (ac - 1 != 0)
        if (flags_handler(&flags, &error, ac - 1, &av[1]) && error < 0)
            return log_error("A problem occured while parsing flags\n");
    printf("Delay: %lf\nUID: %d\nFrames: %ld\n", flags.delay,
        flags.UID, flags.frames);
    tests(&error);
    if (error < 0)
        return 84;
    return 0;
}
