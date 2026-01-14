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
    unsigned int *tasks = (unsigned int *)safe_alloc(6, error, sizeof(int));

    if (*error < 0)
        return NULL;
    for (int i = 0; i < 7; i++)
        tasks[i] = 0;
    return tasks;
}

static char *init_status_buffer(char *pid, int *error, collector_t **collector)
{
    char *buffer = (char *)safe_alloc(strlen(FILE_STATUS) + strlen(pid) - 2,
        error, sizeof(char));

    if (!buffer || *error < 0)
        return NULL;
    collector_add(collector, buffer);
    sprintf(buffer, FILE_STATUS, pid);
    return buffer;
}

static void clear_tasks(unsigned int **tasks)
{
    for (int i = 0; i < 6; i++)
        (*tasks)[i] = 0;
}

static void add_task_to_count(unsigned int **tasks, int entry)
{
    (*tasks)[entry] += 1;
    return;
}

// TASKS ORDER = TOTAL ; RUNNING ; SLEEPING ; DISKS ; STOPPED ; ZOMBIE
static void update_single_task(unsigned int **tasks, char type, int *error)
{
    switch (type) {
        case 'R':
            return add_task_to_count(tasks, 1);
        case 'I':
        case 'S':
            return add_task_to_count(tasks, 2);
        case 'D':
            return add_task_to_count(tasks, 3);
        case 'T':
            return add_task_to_count(tasks, 4);
        case 'Z':
            return add_task_to_count(tasks, 5);
        default:
            *error = -1;
            return;
    }
}

static void update_and_clear(unsigned int **tasks, int *error,
    collector_t **collector)
{
    if (*error >= 0)
        (*tasks)[0] = (*tasks)[0] + (*tasks)[1] + (*tasks)[2] + (*tasks)[3] +
            (*tasks)[4] + (*tasks)[5];
    collector_clear(collector);
}

static void get_task_type(unsigned int **tasks, char *task_file, int *error)
{
    char *file_buff;
    char *buff_buff;

    if (!error)
        return;
    file_buff = get_system_file(error, task_file);
    if (!file_buff || *error < 0)
        return;
    buff_buff = strstr(file_buff, "State:");
    while (*buff_buff != '\t' && *buff_buff)
        buff_buff++;
    if (*buff_buff == 0) {
        *error = -1;
        pretty_free(1, file_buff);
        return;
    }
    buff_buff++;
    update_single_task(tasks, *buff_buff, error);
    pretty_free(1, file_buff);
}

void update_tasks(unsigned int **tasks, int *error)
{
    collector_t *collector = init_collector();
    size_t size = file_count(PROC_FOLDER);
    char **pids;
    char *buffer;

    if (!collector || !error || !tasks || !size)
        return;
    clear_tasks(tasks);
    pids = get_current_process(PROC_FOLDER, error, &collector);
    if (error < 0 || !pids)
        return;
    for (int i = 0; i < size; i++) {
        if (!pids[i])
            continue;
        buffer = init_status_buffer(pids[i], error, &collector);
        get_task_type(tasks, buffer, error);
        if (*error < 0)
            break;
    }
    return update_and_clear(tasks, error, &collector);
}
