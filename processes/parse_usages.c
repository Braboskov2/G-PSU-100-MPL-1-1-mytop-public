/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_usages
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

void update_process_mem(process_info_t **task)
{
    int local_error = 0;
    char *mem_buffer = get_system_file(&local_error, MEM_PATH);
    char *buff = NULL;

    if (!mem_buffer || !task || local_error < 0) {
        if (task)
            (*task)->ram_usage = 0;
        return;
    }
    buff = strstr(mem_buffer, "MemTotal") + 10;
    (*task)->ram_usage = ((double)(*task)->resident_memory / atoll(buff)) * 100;
    pretty_free(1, mem_buffer);
    return;
}
