/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_users
*/

#include "garbage_collector.h"
#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdarg.h>

static int get_users_count(char *file_buff, int size)
{
    int counter = 0;
    char *buffer = NULL;

    for (int i = 0; i + 384 <= size; i += 384) {
        buffer = file_buff + i;
        counter += (*(short *)buffer == 7) ? 1 : 0;
    }
    return counter;
}

int get_active_users(void)
{
    int local_error = 0;
    char *file_buffer = get_file_buffer(&local_error, "/var/run/utmp", NULL);
    int size = get_file_size(&local_error, "/var/run/utmp");
    int counter = 0;

    if (!file_buffer || size <= 0 || local_error < 0)
        return 0;
    counter = get_users_count(file_buffer, size);
    pretty_free(1, file_buffer);
    return counter;
}
