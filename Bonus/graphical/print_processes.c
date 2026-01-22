/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_processes
*/
#include "top.h"

void print_processes(WINDOW *win, top_t *top, int x, int y)
{
    int n = 0;

    wattron(win, COLOR_PAIR(2));
    wmove(win, y, x);
    wprintw(win, "%7s %-8s %3s %3s %7s %6s %6s %c %5s %5s %9s %n",
        "PID", "USER", "PR", "NI", "VIRT", "RES", "SHR", 'S', "%CPU",
        "%MEM", "TIME+", &n);
    wprintw(win, "%-*s", COLS - n, "COMMAND");
    wattroff(win, COLOR_PAIR(2));
}
