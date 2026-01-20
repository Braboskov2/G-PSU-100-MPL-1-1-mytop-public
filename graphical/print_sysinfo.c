/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_sysinfo
*/
#include "top.h"
#include <math.h>
    // KIB,
    // MIB,
    // GIB,
    // TIB,
    // PIB,
    // EIB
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

int print_ram(ncurses_t *ncurses_elem, top_t *top)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    long long *ram = top->system->ram_usage;
    long long *swap = top->system->swap_usage;

    wmove(sysinfo, 4, 1);
    print_unit_ram(&top->system->ram_display, sysinfo);
    if (wprintw(sysinfo, " Mem :  %7.1f total,  %7.1f free, "
            " %7.1f used,  %7.1f buff/cache",
            TOUNIT(ram[0], top), TOUNIT(ram[1], top),
            TOUNIT(ram[2], top), TOUNIT(ram[3], top)))
        return 1;
    wmove(sysinfo, 5, 1);
    print_unit_ram(&top->system->ram_display, sysinfo);
    if (wprintw(sysinfo, " Swap:  %7.1f total,  %7.1f free,  "
            "%7.1f used,  %7.1f avail Mem",
            TOUNIT(swap[0], top), TOUNIT(swap[1], top),
            TOUNIT(swap[2], top), TOUNIT(swap[3], top)))
        return 1;
    return 0;
}

int print_cpu_use(ncurses_t *ncurses_elem, top_t *top)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    double *cpu_usage = top->system->cpu_usage;

    wmove(sysinfo, 3, 1);
    if (wprintw(sysinfo, "%%Cpu(s):  %.1f us,  %.1f sy,  %.1f ni,  %.1f "
            "id,  %.1f wa,  %.1f hi,  %.1f si,  %.1f st", cpu_usage[0],
            cpu_usage[2], cpu_usage[1], cpu_usage[3], cpu_usage[4],
            cpu_usage[5], cpu_usage[6], cpu_usage[7]))
        return 1;
    return 0;
}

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
