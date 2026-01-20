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

static void bottom(int *error, top_flags_t *flags)
{
    top_t *top = init_specs(error);
    ncurses_t ncurses = {0};

    if (!top || *error < 0)
        return;
    curses_on();
    init_elem(&ncurses);
    while (true) {
        if (getch() == 'q' || *error < 0)
            break;
        update_specs(&top, error);
        if (update_terminal(&ncurses, top))
            break;
        timeout(flags->delay * 1000);
    }
    delete_elem(&ncurses);
    if (top)
        delete_specs(&top);
    curses_off();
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
    bottom(&error, &flags);
    if (error < 0)
        return 84;
    return 0;
}
