/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_load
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

double *init_load(int *error)
{
    double *load = (double *)safe_alloc(3, error, 8);

    if (*error < 0)
        return NULL;
    for (int i = 0; i <= 3; i++)
        load[i] = 0.0;
    return load;
}

static void clear_load(double **load)
{
    for (int i = 0; i < 3; i++)
        (*load)[i] = 0.0;
}

void update_load(double **load, int *error)
{
    char *load_buff = get_file_buffer(error, LOAD_PATH, NULL);
    char *temp_buff;

    if (!load || *error < 0)
        return;
    clear_load(load);
    temp_buff = load_buff;
    for (int i = 0; i < 3; i++) {
        (*load)[i] = atof(temp_buff);
        while (*temp_buff != ' ' && *temp_buff != 0)
            temp_buff++;
        if (!(*load_buff)) {
            *error = -1;
            return;
        }
        temp_buff++;
    }
    pretty_free(1, load_buff);
}
