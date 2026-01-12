/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** garbage_collector
*/

#include "garbage_collector.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdarg.h>
#include <sys/stat.h>

static void pretty_free(size_t count, ...)
{
    va_list ap;
    void *value = NULL;

    va_start(ap, count);
    for (int i = 0; i < count; i++) {
        value = va_arg(ap, void *);
        if (value)
            free(value);
        value = NULL;
    }
    va_end(ap);
}

collector_t *init_collector(void)
{
    collector_t *collector = malloc(sizeof(collector_t));

    if (!collector)
        return NULL;
    collector->data = NULL;
    collector->next = NULL;
    return collector;
}

void collector_add(collector_t **collector, void *data)
{
    collector_t *new_node;
    collector_t *buffer;

    if (!collector || !(*collector))
        return;
    buffer = (*collector);
    if (!(*collector)->data) {
        (*collector)->data = data;
        return;
    }
    new_node = malloc(sizeof(collector_t));
    new_node->data = data;
    new_node->next = NULL;
    while (buffer->next != NULL)
        buffer = buffer->next;
    buffer->next = new_node;
}

void collector_clear(collector_t **collector)
{
    collector_t *last;
    collector_t *buffer;

    if (!collector || !(*collector))
        return;
    last = (*collector)->next;
    buffer = (*collector);
    while ((*collector)->next) {
        while (last->next) {
            last = last->next;
            buffer = buffer->next;
        }
        buffer->next = NULL;
        pretty_free(2, last->data, last);
        last = (*collector)->next;
        buffer = (*collector);
    }
    buffer = (*collector)->next;
    pretty_free(2, (*collector)->data, (*collector));
}
