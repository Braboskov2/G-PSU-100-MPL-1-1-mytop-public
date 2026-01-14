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

long long *init_cpu_usage(int *error)
{
    long long *cpu_usage = safe_alloc(9, error, sizeof(long long));
    char *cpu_info = get_system_file(error, CPU_PATH);
    char *temp_buffer;

    if (!cpu_usage || !cpu_info || *error < 0)
        return NULL;
    temp_buffer = cpu_info;
    cpu_info += 5;
    for (int i = 0; i <= 9; i++)
        cpu_usage[i] = 0;
    for (int i = 1; i < 9; i++) {
        cpu_usage[i] = atoll(cpu_info);
        cpu_usage[0] += cpu_usage[i];
        while (*cpu_info != ' ' && *cpu_info != '\0')
            cpu_info++;
        cpu_info++;
    }
    pretty_free(1, temp_buffer);
    return cpu_usage;
}

double *update_cpu_usage(long long **snapshot, int *error)
{
    long long *new_usage = init_cpu_usage(error);
    double *percentages = safe_alloc(8, error, sizeof(double));

    if (!snapshot || !percentages || !new_usage || *error < 0)
        return NULL;
    for (int i = 0; i < 8; i++) {
        percentages[i] = (double)(new_usage[i + 1] - (*snapshot)[i + 1]) /
            (new_usage[0] - (*snapshot)[0]);
        percentages[i] *= 100;
    }
    pretty_free(1, *snapshot);
    *snapshot = new_usage;
    return percentages;
}
