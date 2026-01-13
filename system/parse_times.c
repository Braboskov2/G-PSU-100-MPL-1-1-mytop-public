/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_times
*/

#include "top.h"
#include "garbage_collector.h"
#include <time.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

void update_clock(top_time_t *values)
{
    time_t current = time(NULL);
    struct tm *local = localtime(&current);

    values->hour = local->tm_hour;
    values->min = local->tm_min;
    values->sec = local->tm_sec;
    values->type = BASIC;
    pretty_free(1, local);
    return;
}

void update_uptime(top_time_t *values, int *error)
{
    char *uptime = get_file_buffer(error, UPTIME_PATH, NULL);
    long time = 0.0;

    if (*error < 0)
        return;
    time = atol(uptime);
    values->hour = time / 3600;
    values->min = (time % 3600) / 60;
    values->sec = (time % 3600) % 60;
    values->type = BASIC;
    if (values->hour == 0)
        values->type = MINUTES;
    if (values->hour >= 24)
        values->type = DAYS;
    pretty_free(1, uptime);
    return;
}
