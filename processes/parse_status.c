/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_names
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

static int get_name_size(char *buffer)
{
    int counter = 0;

    if (!buffer)
        return 0;
    while (*buffer && *buffer != '\n') {
        counter++;
        buffer++;
    }
    return counter;
}

static void move_to_val(char **buffer)
{
    if (!buffer || !(*buffer))
        return;
    while (*(*buffer) && *(*buffer) != ' ')
        (*buffer)++;
    if (*(*buffer))
        (*buffer)++;
}

static void update_process_memory(process_info_t **tasks,
    char *status_buffer, int *error)
{
    char *buff = NULL;

    buff = strstr(status_buffer, "VmSize");
    move_to_val(&buff);
    (*tasks)->virtual_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr(status_buffer, "VmRSS");
    move_to_val(&buff);
    (*tasks)->resident_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr(status_buffer, "RssFile");
    move_to_val(&buff);
    (*tasks)->shared_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr(status_buffer, "RssShmem");
    move_to_val(&buff);
    (*tasks)->shared_memory += (!buff) ? 0 : atoll(buff);
}

void update_status_info(process_info_t **tasks, char *pid_path, int *error)
{
    char *status_buffer = NULL;
    char *buff = NULL;

    if (!tasks || !pid_path || !error)
        return;
    status_buffer = get_system_file(error, pid_path);
    if (!status_buffer)
        return;
    buff = strstr(status_buffer, "Name") + 6;
    if (status_buffer)
        (*tasks)->pname = strndup(buff, get_name_size(buff));
    buff = strstr(status_buffer, "State") + 7;
    (*tasks)->process_status = *buff;
    (*tasks)->ram_display = KIB;
    update_process_memory(tasks, status_buffer, error);
    update_process_mem(tasks);
    (*tasks)->cpu_usage = 0.0;
    pretty_free(2, status_buffer, pid_path);
}
