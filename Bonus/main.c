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

static void shift_unit(top_t *top)
{
    if (RAMUNI(top) == PIB)
        RAMUNI(top) = KIB;
    else
        RAMUNI(top)++;
}

static int main_loop(top_flags_t *flags, top_t *top, ncurses_t
    *ncurses)
{
    int error = 0;
    int temp = 0;
    int ch = 0;

    while (true) {
        ch = getch();
        if (flags->frames > 0)
            temp++;
        if (ch == 'q' || error < 0 ||
            (temp >= flags->frames && flags->frames > 0))
            break;
        if (ch == 'E')
            shift_unit(top);
        update_specs(&top, &error);
        if (error)
            break;
        update_terminal(ncurses, top);
        timeout(flags->delay * 1000);
    }
    return error;
}

static void bottom(int *error, top_flags_t *flags)
{
    top_t *top = init_specs(error);
    ncurses_t ncurses = {0};

    if (!top || *error < 0)
        return;
    curses_on();
    init_elem(&ncurses);
    *error = main_loop(flags, top, &ncurses);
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
    bottom(&error, &flags);
    if (error < 0)
        return 84;
    return 0;
}
