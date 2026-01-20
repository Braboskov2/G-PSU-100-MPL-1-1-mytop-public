/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** dir_parser
*/

#include "top.h"
#include "garbage_collector.h"
#include <dirent.h>
#include <stddef.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/stat.h>

static int is_process(char *file_name)
{
    if (!file_name)
        return 0;
    while (*file_name) {
        if (*file_name < '0' || *file_name > '9')
            return 0;
        file_name++;
    }
    return 1;
}

int file_count(char *pathfile)
{
    struct dirent *dir_files;
    DIR *dir;
    int count = 0;

    if (!pathfile)
        return 0;
    dir = opendir(pathfile);
    if (!dir)
        return 0;
    dir_files = readdir(dir);
    while (dir_files != NULL) {
        if (!dir_files)
            break;
        count += 1;
        dir_files = readdir(dir);
    }
    closedir(dir);
    return count;
}

static char **init_pid_table(char *path, int *error,
    collector_t **collector, int *size)
{
    char **value;

    if (!size)
        return NULL;
    value = (char **)safe_alloc(*size, error, sizeof(char *));
    if (!value || *error < 0)
        return NULL;
    collector_add(collector, value);
    for (int i = 0; i < *size; i++)
        value[i] = NULL;
    return value;
}

static DIR *safe_opendir(struct dirent **dir_files, int *error, char *pathfile)
{
    DIR *dir = NULL;

    if (!pathfile || !dir_files) {
        *error = -1;
        return NULL;
    }
    dir = opendir(pathfile);
    if (!dir) {
        *error = -1;
        return NULL;
    }
    (*dir_files) = readdir(dir);
    if (!(*dir_files)) {
        *error = -1;
        return NULL;
    }
    return dir;
}

static void *null_and_return(int *error, DIR *dir)
{
    if (error)
        *error = -1;
    if (dir)
        closedir(dir);
    return NULL;
}

char **get_current_process(char *pathfile, int *error,
    collector_t **collector, int *size)
{
    struct dirent *dir_files;
    DIR *dir = safe_opendir(&dir_files, error, pathfile);
    char **value;

    if (!dir || !dir_files || *error < 0)
        return NULL;
    value = init_pid_table(pathfile, error, collector, size);
    if (!value)
        return null_and_return(error, dir);
    for (int i = 0; dir_files && i < *size; i++) {
        value[i] = (is_process(dir_files->d_name)) ?
            strdup(dir_files->d_name) : NULL;
        collector_add(collector, value[i]);
        dir_files = readdir(dir);
    }
    if (closedir(dir) < 0)
        return null_and_return(error, NULL);
    return value;
}

char *init_status_buffer(char *pid, int *error, collector_t **collector)
{
    char *buffer = (char *)safe_alloc(strlen(FILE_STATUS) + strlen(pid) - 2,
        error, sizeof(char));

    if (!buffer || *error < 0) {
        pretty_free(1, buffer);
        return NULL;
    }
    if (collector)
        collector_add(collector, buffer);
    if (sprintf(buffer, FILE_STATUS, pid) <= 0)
        *error = -1;
    return buffer;
}

char *init_stat_buffer(char *pid, int *error, collector_t **collector)
{
    char *buffer = (char *)safe_alloc(strlen(FILE_STAT) + strlen(pid) - 2,
        error, sizeof(char));

    if (!buffer || *error < 0) {
        pretty_free(1, buffer);
        return NULL;
    }
    if (collector)
        collector_add(collector, buffer);
    if (sprintf(buffer, FILE_STAT, pid) <= 0)
        *error = -1;
    return buffer;
}

char *init_user_buffer(char *pid, int *error, collector_t **collector)
{
    char *buffer = (char *)safe_alloc(strlen(PID_FOLDER) + strlen(pid) - 2,
        error, sizeof(char));

    if (!buffer || *error < 0) {
        pretty_free(1, buffer);
        return NULL;
    }
    if (collector)
        collector_add(collector, buffer);
    if (sprintf(buffer, PID_FOLDER, pid) <= 0)
        *error = -1;
    return buffer;
}
