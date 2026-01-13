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

int get_active_users(int *error, collector_t **collector)
{
    char *file_buffer = get_file_buffer(error, "/var/run/utmp", NULL);
    char *buff;
    int size = get_file_size(error, "/var/run/utmp");
    char buffer[384] = {0};
    int type = 0;
    int counter = 0;

    buff = file_buffer;
    for (int j = 0; j < size; j++) {
        for (int i = 0; i < 384; i++) {
            buffer[i] = *buff;
            buff++;
        }
        type = *(int *)buffer;
        counter += (type == 7) ? 1 : 0;
        j += 383;
    }
    return counter;
}
