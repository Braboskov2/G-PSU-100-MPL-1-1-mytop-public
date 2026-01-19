/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** process_parser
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

static void get_process_user(process_info_t **tasks, char *path, int *error)
{
    struct stat process;

    if (stat(path, &process) < 0) {
        *error = -1;
        return;
    }
    (*tasks)->owneruid = process.st_uid;
}

static int is_process(char *file_name)
{
    while (*file_name) {
        if (*file_name < '0' || *file_name > '9')
            return 0;
        file_name++;
    }
    return 1;
}

static void clear_old_processes(process_info_t **processes, int size)
{
    if (!processes)
        return;
    for (int i = 0; i < size; i++)
        if (processes[i])
            pretty_free(2, processes[i]->pname, processes[i]);
    pretty_free(1, processes);
}

static process_info_t *init_single_process(int *error, char *pid)
{
    process_info_t *task;

    if (!error || *error < 0 || !pid || !is_process(pid))
        return NULL;
    task = malloc(sizeof(process_info_t));
    if (!task) {
        *error = -1;
        return NULL;
    }
    task->pid = atol(pid);
    update_status_info(&task, init_status_buffer(pid, error, NULL), error);
    get_process_user(&task, init_user_buffer(pid, error, NULL), error);
    update_stats_info(&task, init_stat_buffer(pid, error, NULL), error);
    return task;
}

process_info_t **init_processes(int *error, int *size)
{
    collector_t *collector = init_collector();
    char **proc_buffer;
    process_info_t **proc;

    if (!error || !collector || !size)
        return NULL;
    *size = file_count(PROC_FOLDER);
    proc_buffer = get_current_process(PROC_FOLDER, error, &collector);
    proc = (process_info_t **)safe_alloc(*size, error,
        sizeof(process_info_t *));
    if (!proc || !proc_buffer || *error < 0)
        return NULL;
    proc[(*size)] = NULL;
    for (int i = 0; i < *size; i++)
        proc[i] = init_single_process(error, proc_buffer[i]);
    collector_clear(&collector);
    return proc;
}

void update_processes(process_info_t ***processes, int *error, int *size)
{
    process_info_t **new;
    process_info_t **buff;
    int size_buff = 0;

    if (!error || !processes || !(*processes) || !size)
        return;
    size_buff = *size;
    new = init_processes(error, size);
    if (!new || *error < 0)
        return;
    buff = (*processes);
    (*processes) = new;
    clear_old_processes(buff, size_buff);
    buff = NULL;
}

void delete_processes(process_info_t **process, int *size)
{
    if (!process || !size || !(*size))
        return;
    for (int i = 0; i < *size; i++)
        if (process[i])
            pretty_free(2, process[i]->pname, process[i]);
    pretty_free(1, process);
}
