/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** main
*/
#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

static void tests(int *error)
{
    top_t *top = init_specs(error);

    printf("\n%d\n", *error);
    if (!top)
        return;
    for (int i = 0; i < top->process_count; i++)
        if (top->process[i])
            printf("%ld - %s\n", top->process[i]->pid, top->process[i]->pname);
    update_specs(&top, error);
    for (int i = 0; i < top->process_count; i++)
        if (top->process[i])
            printf("%ld - %s\n", top->process[i]->pid, top->process[i]->pname);
    delete_specs(&top);
}

int main(int ac, char **av)
{
    top_flags_t flags = {3.0, -1, 0};
    int error = 0;

    if (ac == 2 && !strcmp(av[1], "-h"))
        return handle_h_flag();
    if ((ac - 1) % 2 != 0)
        return log_error("Wrong arguments passed, use -h for more info\n");
    if (ac - 1 != 0)
        if (flags_handler(&flags, &error, ac - 1, &av[1]) && error < 0)
            return log_error("A problem occured while parsing flags\n");
    printf("Delay: %lf\nUID: %d\nFrames: %ld\n", flags.delay,
        flags.UID, flags.frames);
    tests(&error);
    if (error < 0)
        return 84;
    return 0;
}
