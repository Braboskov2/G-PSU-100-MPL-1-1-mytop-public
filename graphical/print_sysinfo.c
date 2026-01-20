/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_sysinfo
*/
#include "top.h"

int print_tasks(ncurses_t *ncurses_elem, top_t *top)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    unsigned int *tasks = top->system->tasks;

    wmove(sysinfo, 2, 1);
    if (wprintw(sysinfo, "Tasks: %i total,\t%i running,\t%i sleeping,\t%i "
            "stopped,\t%i zombie", tasks[0], tasks[1], tasks[2], tasks[4],
            tasks[5]))
        return 1;
    return 0;
}

int print_times_load(ncurses_t *ncurses_elem, top_t *top)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;

    wmove(sysinfo, 1, 1);
    if (wprintw(sysinfo, "top - %02i:%02i:%02i up ", CURRHOUR(top),
            CURRMIN(top), CURRSEC(top)))
        return 1;
    if (UPTYPE(top) == BASIC)
        if (wprintw(sysinfo, "%i:%02i,\t", UPHOUR(top), UPMIN(top)))
            return 1;
    if (UPTYPE(top) == MINUTES)
        if (wprintw(sysinfo, "%i min,\t", UPMIN(top)))
            return 1;
    if (UPTYPE(top) == DAYS)
        if (wprintw(sysinfo, "%i days,\t%i:%i\t", UPHOUR(top) / 24,
                UPHOUR(top) % 24, UPMIN(top)))
            return 1;
    if (wprintw(sysinfo, "%lu user,\tload average: %.2f, %.2f, %.2f",
            CURRUSERS(top), LOAD1(top), LOAD5(top), LOAD15(top)))
        return 1;
    return 0;
}
