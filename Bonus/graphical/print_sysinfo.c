/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_sysinfo
*/
#include "top.h"
#include <math.h>

static int print_unit_ram(memory_display_t *unit, WINDOW *window)
{
    int err = 0;

    if (*unit == KIB)
        err = wprintw(window, "KiB");
    if (*unit == MIB)
        err = wprintw(window, "MiB");
    if (*unit == GIB)
        err = wprintw(window, "GiB");
    if (*unit == TIB)
        err = wprintw(window, "TiB");
    if (*unit == PIB)
        err = wprintw(window, "PiB");
    if (*unit == EIB)
        err = wprintw(window, "EiB");
    if (err)
        return 1;
    return 0;
}

int print_ram(WINDOW *win, top_t *top, int x, int y)
{
    long long *ram = top->system->ram_usage;
    long long *swap = top->system->swap_usage;

    wmove(win, y, x);
    print_unit_ram(&top->system->ram_display, win);
    if (wprintw(win, " Mem :  %7.1f total,  %7.1f free, "
            " %7.1f used,  %7.1f buff/cache",
            TOUNIT(ram[0], top), TOUNIT(ram[1], top),
            TOUNIT(ram[2], top), TOUNIT(ram[3], top)))
        return 1;
    wmove(win, y + 1, x);
    print_unit_ram(&top->system->ram_display, win);
    if (wprintw(win, " Swap:  %7.1f total,  %7.1f free,  "
            "%7.1f used,  %7.1f avail Mem",
            TOUNIT(swap[0], top), TOUNIT(swap[1], top),
            TOUNIT(swap[2], top), TOUNIT(swap[3], top)))
        return 1;
    return 0;
}

int print_cpu_use(WINDOW *win, top_t *top, int x, int y)
{
    double *cpu_usage = top->system->cpu_usage;

    wmove(win, y, x);
    if (wprintw(win, "%%Cpu(s):%4.1f us,%4.1f sy,%4.1f ni,%4.1f "
            "id,%4.1f wa,%4.1f hi,%4.1f si,%4.1f st", cpu_usage[0],
            cpu_usage[2], cpu_usage[1], cpu_usage[3], cpu_usage[4],
            cpu_usage[5], cpu_usage[6], cpu_usage[7]))
        return 1;
    return 0;
}

int print_tasks(WINDOW *win, top_t *top, int x, int y)
{
    unsigned int *tasks = top->system->tasks;

    wmove(win, y, x);
    if (wprintw(win, "Tasks:%4i total,%4i running,%4i sleeping,%4i "
            "stopped,%4i zombie", tasks[0], tasks[1], tasks[2], tasks[4],
            tasks[5]))
        return 1;
    return 0;
}

int print_times_load(WINDOW *win, top_t *top, int x, int y)
{
    wmove(win, y, x);
    if (wprintw(win, "top - %02i:%02i:%02i up ", CURRHOUR(top),
            CURRMIN(top), CURRSEC(top)))
        return 1;
    if (UPTYPE(top) == BASIC)
        if (wprintw(win, "%2i:%02i,", UPHOUR(top), UPMIN(top)))
            return 1;
    if (UPTYPE(top) == MINUTES)
        if (wprintw(win, "%2i min,", UPMIN(top)))
            return 1;
    if (UPTYPE(top) == DAYS)
        if (wprintw(win, "%i days, %2i:%02i", UPHOUR(top) / 24,
                UPHOUR(top) % 24, UPMIN(top)))
            return 1;
    if (wprintw(win, "%3lu %s,  load average:%5.2f,%5.2f,%5.2f",
            CURRUSERS(top), (CURRUSERS(top) > 1) ? "users" : "user", LOAD1(top),
            LOAD5(top), LOAD15(top)))
        return 1;
    return 0;
}
