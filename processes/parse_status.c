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

static void update_process_memory(process_info_t **tasks,
    char *status_buffer, int *error)
{
    char *buff = NULL;

    buff = strstr("VmSize", status_buffer);
    (*tasks)->virtual_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr("VmRSS", status_buffer);
    (*tasks)->resident_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr("RssFile", status_buffer);
    (*tasks)->shared_memory = (!buff) ? 0 : atoll(buff);
    buff = strstr("RssShmem", status_buffer);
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
    // buff = strstr("Uid", status_buffer) + 5;
    // (*tasks)->owneruid = atol(buff);
    // buff = strstr("Name", status_buffer) + 6;
    // (*tasks)->pname = strndup(buff, get_name_size(buff));
    // buff = strstr("State", status_buffer) + 7;
    // (*tasks)->process_status = *buff;
    update_process_memory(tasks, status_buffer, error);
    pretty_free(2, status_buffer, pid_path);
}
