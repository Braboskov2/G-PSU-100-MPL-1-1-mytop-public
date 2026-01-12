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
    double *load = (double *)safe_alloc(9, error, 8);

    if (*error < 0)
        return NULL;
    for (int i = 0; i <= 10; i++)
        load[i] = 0;
    return load;
}