/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** update_terminal.c
*/
#include "top.h"

static int update_text(top_t *top)
{
    print_times_load(stdscr, top, 0, 0);
    print_tasks(stdscr, top, 0, 1);
    print_cpu_use(stdscr, top, 0, 2);
    print_ram(stdscr, top, 0, 3);
    print_processes(stdscr, top, 0, 6);
    return 0;
}

int update_terminal(top_t *top)
{
    if (erase())
        return 1;
    if (update_text(top))
        return 1;
    if (refresh())
        return 1;
    return 0;
}
