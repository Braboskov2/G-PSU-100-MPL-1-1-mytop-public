/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** update_terminal.c
*/
#include "top_structs.h"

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
    if (werase(sysinfo) || werase(process))
        return 1;
    if (box_set(sysinfo, vbox, hbox) || box_set(process, vbox, hbox))
        return 1;
    return 0;
}

static int update_text(ncurses_t *ncurses_elem)
{
    WINDOW *sysinfo = ncurses_elem->sysinfo;
    WINDOW *process = ncurses_elem->process;

    for (int i = 1; i < COLS - 1; i++)
        if (mvwprintw(process, 1, i, "%ls", L"█") < 0)
            return 1;
    if (mvwprintw(sysinfo, 2, 2, "current lines and cols : %i %i", LINES, COLS)
        < 0)
        return 1;
    return 0;
}

int update_terminal(ncurses_t *ncurses_elem)
{
    if (update_windows(ncurses_elem))
        return 1;
    if (update_text(ncurses_elem))
        return 1;
    if (wrefresh(ncurses_elem->sysinfo) || wrefresh(ncurses_elem->process))
        return 1;
    return 0;
}
