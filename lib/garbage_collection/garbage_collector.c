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

    collector->data = NULL;
    collector->next = NULL;
    return collector;
}

void collector_add(collector_t **collector, void *data)
{
    collector_t *new_node;
    collector_t *buffer = (*collector);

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
    collector_t *last = (*collector)->next;
    collector_t *buffer = (*collector);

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

int main(void)
{
    char *test_1 = malloc(sizeof(char) * 32);
    char *test_2 = malloc(sizeof(char) * 12);
    char *test_3 = malloc(sizeof(char) * 2);
    collector_t *collector = init_collector();

    collector_add(&collector, test_1);
    collector_add(&collector, test_2);
    collector_add(&collector, test_3);
    collector_clear(&collector);
    return 0;
}
