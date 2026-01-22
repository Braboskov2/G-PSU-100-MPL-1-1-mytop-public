/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** update_terminal.c
*/
#include "top.h"

static int update_window_size(ncurses_t *ncurses_elem)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    WINDOW *process = ncurses_elem->process;
    int sysheight = LINES * ncurses_elem->sysratio;
    int prcheight = LINES - sysheight;

    if (!sysinfo || !process)
        return 1;
    if (sysheight + prcheight > LINES)
        prcheight = LINES - sysheight;
    if (wresize(sysinfo, sysheight, COLS) || mvwin(sysinfo, 0, 0) ||
        wresize(process, prcheight, COLS) || mvwin(process, sysheight, 0))
        return 1;
    return 0;
}

static int update_windows(ncurses_t *ncurses_elem)
{
    cchar_t *vbox = &ncurses_elem->my_specials[0];
    cchar_t *hbox = &ncurses_elem->my_specials[1];
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    WINDOW *process = ncurses_elem->process;

    if (update_window_size(ncurses_elem))
        return 1;
    if (box_set(sysinfo, vbox, hbox) || box_set(process, vbox, hbox))
        return 1;
    return 0;
}

static int update_text(ncurses_t *ncurses_elem, top_t *top)
{
    WINDOW *prc = ncurses_elem->process;
    WINDOW *sys = ncurses_elem->sysinfo;

    if (print_times_load(sys, top, 1, 1) || print_tasks(sys, top, 1, 2) ||
        print_cpu_use(sys, top, 1, 2) || print_ram(sys, top, 1, 3))
        return 1;
    for (int i = 1; i < COLS - 1; i++)
        if (mvwprintw(prc, 1, i, "%ls", L"█") < 0)
            return 1;
    print_processes(prc, top, 1, 1);
    return 0;
}

int update_terminal(ncurses_t *ncurses_elem, top_t *top)
{
    if (werase(ncurses_elem->sysinfo) || werase(ncurses_elem->process))
        return 1;
    if (update_text(ncurses_elem, top))
        return 1;
    if (update_windows(ncurses_elem))
        return 1;
    if (wrefresh(ncurses_elem->sysinfo) || wrefresh(ncurses_elem->process))
        return 1;
    return 0;
}
