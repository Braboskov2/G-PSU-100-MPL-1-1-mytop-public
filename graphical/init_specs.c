/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** init_specs
*/
#include "top.h"
#include <unistd.h>
#include <sys/time.h>

top_t *init_specs(void)
{
    int size = 0;
    int error = 0;
    system_info_t *system = init_system(&error);
    process_info_t **process = init_processes(&error, &size);
    top_t *top = malloc(sizeof(top_t));

    if (error || !top) {
        pretty_free(1, top);
        return NULL;
    }
    usleep(200000);
    update_processes(&process, &error, &size);
    update_system(&system, &error);
    if (error) {
        pretty_free(1, top);
        return NULL;
    }
    top->process = process;
    top->system = system;
    top->error = error;
    top->process_count = size;
    return top;
}