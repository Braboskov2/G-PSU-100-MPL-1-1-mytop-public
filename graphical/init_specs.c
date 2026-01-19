/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** init_specs
*/
#include "top.h"
#include <unistd.h>
#include <sys/time.h>

top_t *init_specs(int *error)
{
    top_t *top = malloc(sizeof(top_t));

    if (*error || !top) {
        pretty_free(1, top);
        return NULL;
    }
    top->process_count = 0;
    top->process = init_processes(error, &top->process_count);
    if (*error < 0)
        return NULL;
    top->system = init_system(error);
    if (*error < 0)
        return NULL;
    usleep(200000);
    update_processes(&top->process, error, &top->process_count);
    update_system(&top->system, error);
    if (*error) {
        pretty_free(1, top);
        return NULL;
    }

    return top;
}

void update_specs(top_t *top, int *error)
{
    update_system(&top->system, error);
    if (*error)
        return;
    update_processes(&top->process, error, &top->process_count);
    if (*error)
        return;
}

void delete_specs(top_t **top)
{
    delete_processes((*top)->process, &(*top)->process_count);
    delete_system((*top)->system);
    pretty_free(1, (*top));
    (*top) = NULL;
}
