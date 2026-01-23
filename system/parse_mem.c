/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_mem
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

static long long get_entry(char *type, char *ptr)
{
    char *buff = strstr(ptr, type);
    long long value = 0;

    if (!buff)
        return 0;
    while (*buff < '0' || *buff > '9')
        buff++;
    value = atoll(buff);
    return value;
}

static void clear_mem(long long **mem)
{
    if (!mem)
        return;
    for (int i = 0; i < 4; i++)
        (*mem)[i] = 0;
    return;
}

long long *init_mem(int *error)
{
    long long *mem_usage = safe_alloc(4, error, sizeof(long long));

    if (!mem_usage || *error < 0)
        return NULL;
    for (int i = 0; i <= 4; i++)
        mem_usage[i] = 0;
    return mem_usage;
}

void update_mem(long long **mem, int *error)
{
    char *mem_buff = get_system_file(error, MEM_PATH);

    if (!mem || !mem_buff || *error < 0)
        return;
    clear_mem(mem);
    (*mem)[0] = get_entry("MemTotal", mem_buff);
    (*mem)[1] = get_entry("MemFree", mem_buff);
    (*mem)[3] = get_entry("Buffers", mem_buff) +
        get_entry("Cached", mem_buff) +
        get_entry("SReclaimable", mem_buff);
    (*mem)[2] = (*mem)[0] - ((*mem)[1] + (*mem)[3]);
    pretty_free(1, mem_buff);
}

void update_swap(long long **swap, int *error)
{
    char *swap_buff = get_system_file(error, MEM_PATH);

    if (!swap || !swap_buff || *error < 0)
        return;
    clear_mem(swap);
    (*swap)[0] = get_entry("SwapTotal", swap_buff);
    (*swap)[1] = get_entry("SwapFree", swap_buff);
    (*swap)[2] = (*swap)[0] - (*swap)[1];
    (*swap)[3] = get_entry("MemAvailable", swap_buff);
    pretty_free(1, swap_buff);
}
