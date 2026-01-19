/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_cpu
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

long long *init_cpu_ticks(int *error)
{
    long long *cpu_ticks = safe_alloc(9, error, sizeof(long long));
    char *cpu_info = get_system_file(error, CPU_PATH);
    char *temp_buffer;

    if (!cpu_ticks || !cpu_info || *error < 0)
        return NULL;
    temp_buffer = cpu_info;
    cpu_info += 5;
    for (int i = 0; i <= 9; i++)
        cpu_ticks[i] = 0;
    for (int i = 1; i < 9; i++) {
        cpu_ticks[i] = atoll(cpu_info);
        cpu_ticks[0] += cpu_ticks[i];
        while (*cpu_info != ' ' && *cpu_info != '\0')
            cpu_info++;
        cpu_info++;
    }
    pretty_free(1, temp_buffer);
    return cpu_ticks;
}

double *update_cpu_ticks(long long **snapshot, int *error)
{
    long long *new_ticks = init_cpu_ticks(error);
    double *percentages = safe_alloc(8, error, sizeof(double));

    if (!snapshot || !percentages || !new_ticks || *error < 0)
        return NULL;
    for (int i = 0; i < 8; i++) {
        percentages[i] = (double)(new_ticks[i + 1] - (*snapshot)[i + 1]) /
            (new_ticks[0] - (*snapshot)[0]);
        percentages[i] *= 100;
    }
    pretty_free(1, *snapshot);
    *snapshot = new_ticks;
    return percentages;
}
