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

static size_t get_file_size(int *error, char *path)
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
    if (collector)
        collector_add(collector, buffer);
    buffer[file_size] = '\0';
    if (error < 0)
        return NULL;
    if (read(fd, buffer, file_size) < file_size) {
        free(buffer);
        *error = -1;
        return NULL;
    }
    return buffer;
}
