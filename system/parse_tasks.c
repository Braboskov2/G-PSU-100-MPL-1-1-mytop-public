/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_tasks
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

unsigned int *init_tasks(int *error)
{
    unsigned int *tasks = (unsigned int *)safe_alloc(6, error, 4);

    if (*error < 0)
        return NULL;
    for (int i = 0; i <= 7; i++)
        tasks[i] = 0;
    return tasks;
}