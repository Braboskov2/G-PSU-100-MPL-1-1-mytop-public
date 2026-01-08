/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** error_handling
*/
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdarg.h>

int log_error(char *message)
{
    int size = strlen(message);

    write(2, message, size);
    return 84;
}

void *safe_alloc(size_t size, int *error, size_t type)
{
    void *value = malloc(type * (size + 1));

    if (!value) {
        *error = -1;
        return NULL;
    }
    return value;
}

void pretty_free(size_t count, ...)
{
    va_list ap;
    void *value = NULL;

    va_start(ap, count);
    for (int i = 0; i < count; i++)
    {
        value = va_arg(ap, void *);
        if (value)
            free(value);
        value = NULL;
    }
    va_end(ap);
}