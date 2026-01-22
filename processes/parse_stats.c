/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_stats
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

static void avoid_parenright(char **buffer)
{
    if (!buffer)
        return;
    while (*(*buffer) != ')' && *(*buffer))
        (*buffer)++;
}

static void move_buffer(char **buffer, int offset)
{
    if (!buffer || offset <= 0 || offset > 52 || !(*(*buffer)))
        return;
    while (offset > 0) {
        while (*(*buffer) != ' ' && *(*buffer))
            (*buffer)++;
        if (*(*buffer))
            (*buffer)++;
        if (*(*buffer) == '(')
            avoid_parenright(buffer);
        offset -= 1;
    }
}

void update_stats_info(process_info_t **tasks, char *pid_path, int *error)
{
    char *status_buffer;
    char *buff;

    if (!tasks || !pid_path || !error)
        return;
    status_buffer = get_system_file(error, pid_path);
    if (!status_buffer)
        return;
    buff = status_buffer;
    move_buffer(&buff, 17);
    (*tasks)->priority = atol(buff);
    buff = status_buffer;
    move_buffer(&buff, 18);
    (*tasks)->nice_value = atol(buff);
    pretty_free(2, status_buffer, pid_path);
}
