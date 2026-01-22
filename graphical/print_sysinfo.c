/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_sysinfo
*/
#include "top.h"
#include <math.h>

static void print_unit_ram(memory_display_t *unit, WINDOW *window)
{
    if (*unit == KIB)
        wprintw(window, "KiB");
    if (*unit == MIB)
        wprintw(window, "MiB");
    if (*unit == GIB)
        wprintw(window, "GiB");
    if (*unit == TIB)
        wprintw(window, "TiB");
    if (*unit == PIB)
        wprintw(window, "PiB");
    if (*unit == EIB)
        wprintw(window, "EiB");
}

void print_ram(WINDOW *win, top_t *top, int x, int y)
{
    long long *ram = top->system->ram_usage;
    long long *swap = top->system->swap_usage;

    wmove(win, y, x);
    print_unit_ram(&top->system->ram_display, win);
    wprintw(win, " Mem :  %7.1f total,  %7.1f free,  %7.1f used,  %7.1f "
        "buff/cache", TOUNIT(ram[0], top), TOUNIT(ram[1], top),
        TOUNIT(ram[2], top), TOUNIT(ram[3], top));
    wmove(win, y + 1, x);
    print_unit_ram(&top->system->ram_display, win);
    wprintw(win, " Swap:  %7.1f total,  %7.1f free,  %7.1f used,  %7.1f avail "
        "Mem", TOUNIT(swap[0], top), TOUNIT(swap[1], top), TOUNIT(swap[2], top),
        TOUNIT(swap[3], top));
}

void print_cpu_use(WINDOW *win, top_t *top, int x, int y)
{
    double *cpu_usage = top->system->cpu_usage;

    wmove(win, y, x);
    wprintw(win, "%%Cpu(s):%4.1f us,%4.1f sy,%4.1f ni,%4.1f "
        "id,%4.1f wa,%4.1f hi,%4.1f si,%4.1f st", cpu_usage[0],
        cpu_usage[2], cpu_usage[1], cpu_usage[3], cpu_usage[4],
        cpu_usage[5], cpu_usage[6], cpu_usage[7]);
}

void print_tasks(WINDOW *win, top_t *top, int x, int y)
{
    unsigned int *tasks = top->system->tasks;

    wmove(win, y, x);
    wprintw(win, "Tasks:%4i total,%4i running,%4i sleeping,%4i stopped,%4i "
        "zombie", tasks[0], tasks[1], tasks[2], tasks[4], tasks[5]);
}

void print_times_load(WINDOW *win, top_t *top, int x, int y)
{
    wmove(win, y, x);
    wprintw(win, "top - %02i:%02i:%02i up ", CURRHOUR(top), CURRMIN(top),
        CURRSEC(top));
    if (UPTYPE(top) == BASIC)
        wprintw(win, "%2i:%02i,", UPHOUR(top), UPMIN(top));
    if (UPTYPE(top) == MINUTES)
        wprintw(win, "%2i min,", UPMIN(top));
    if (UPTYPE(top) == DAYS)
        wprintw(win, "%i days, %2i:%02i", UPHOUR(top) / 24, UPHOUR(top) % 24,
            UPMIN(top));
    wprintw(win, "%3lu %s,  load average:%5.2f,%5.2f,%5.2f", CURRUSERS(top),
        (CURRUSERS(top) > 1) ? "users" : "user", LOAD1(top), LOAD5(top),
        LOAD15(top));
}
