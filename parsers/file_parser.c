/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** files_parser
*/

#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

static void *free_and_null(int *error, void *value)
{
    *error = -1;
    pretty_free(1, value);
    return NULL;
}

size_t get_file_size(int *error, char *path)
{
    struct stat fs;

    if (stat(path, &fs) < 0 || fs.st_size == 0) {
        *error = -1;
        return 0;
    }
    return fs.st_size;
}

char *get_file_buffer(int *error, char *path, collector_t **collector)
{
    size_t file_size = get_file_size(error, path);
    int fd = open(path, O_RDONLY);
    char *buffer = NULL;

    if (*error < 0 || fd < 0) {
        *error = -1;
        return NULL;
    }
    buffer = (char *)safe_alloc(file_size, error, 1);
    if (error < 0)
        return NULL;
    if (collector)
        collector_add(collector, buffer);
    buffer[file_size] = '\0';
    if (read(fd, buffer, file_size) < file_size)
        return free_and_null(error, buffer);
    close(fd);
    return buffer;
}

char *get_system_file(int *error, char *path)
{
    int fd = open(path, O_RDONLY);
    char buffer[8192];

    if (fd < 0) {
        *error = -1;
        return NULL;
    }
    for (int i = 0; i < sizeof(buffer); i++)
        buffer[i] = '\0';
    if (error < 0) {
        close(fd);
        return NULL;
    }
    if (read(fd, buffer, sizeof(buffer) - 1) <= 0) {
        close(fd);
        *error = -1;
        return NULL;
    }
    close(fd);
    return strdup(buffer);
}
