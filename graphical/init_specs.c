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
    int size = 0;
    system_info_t *system = init_system(error);
    process_info_t **process = init_processes(error, &size);
    top_t *top = malloc(sizeof(top_t));

    if (*error || !top) {
        pretty_free(1, top);
        return NULL;
    }
    usleep(200000);
    update_processes(&process, error, &size);
    update_system(&system, error);
    if (*error) {
        pretty_free(1, top);
        return NULL;
    }
    top->process = process;
    top->system = system;
    top->error = error;
    top->process_count = &size;
    return top;
}

void update_specs(top_t *top)
{
    update_system(&top->system, top->error);
    if (*(top->error))
        return;
    update_processes(&top->process, top->error, top->process_count);
    if (*(top->error))
        return;
}

void delete_specs(top_t *top)
{
    delete_processes(top->process, top->process_count);
    delete_system(top->system);
}