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
    char buffer[384] = {0};

    for (int j = 0; j < size && *file_buff; j++) {
        for (int i = 0; i < 384 && *file_buff; i++) {
            buffer[i] = *file_buff;
            file_buff++;
        }
        counter += (*(int *)file_buff == 7) ? 1 : 0;
        j += 383;
    }
    return counter;
}

int get_active_users(int *error)
{
    char *file_buffer = get_file_buffer(error, "/var/run/utmp", NULL);
    int size = get_file_size(error, "/var/run/utmp");
    int counter = 0;

    if (!file_buffer || size <= 0 || *error < 0)
        return -1;
    counter = get_users_count(file_buffer, size);
    pretty_free(1, file_buffer);
    return counter;
}
