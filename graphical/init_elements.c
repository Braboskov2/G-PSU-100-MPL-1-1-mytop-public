/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** init_elements
*/
#include "stdio.h"
#include "top.h"

static int init_windows(ncurses_t *ncurses_elem)
{
    double sr = ncurses_elem->sysratio;
    double pr = ncurses_elem->prcratio;
    WINDOW *sysinfo = newwin(LINES * sr, COLS, 0, 0);
    WINDOW *process = newwin(LINES * pr, COLS, LINES * sr, 0);

    if (!sysinfo || !process)
        return 1;
    ncurses_elem->sysinfo = sysinfo;
    ncurses_elem->process = process;
    return 0;
}

static int init_special_cchar(cchar_t *my_cchars)
{
    attr_t my_attrs = WA_NORMAL;

    if (!my_cchars)
        return 1;
    if (setcchar(&(my_cchars[0]), L"│", my_attrs, COLOR_BLACK, NULL))
        return 1;
    if (setcchar(&(my_cchars[1]), L"─", my_attrs, COLOR_BLACK, NULL))
        return 1;
    return 0;
}

int init_elem(ncurses_t *ncurses_elem)
{
    cchar_t *my_cchars = malloc(sizeof(cchar_t) * 2);

    if (init_special_cchar(my_cchars)) {
        return -1;
    }
    ncurses_elem->sysratio = (double)(2.0 / 5.0);
    ncurses_elem->prcratio = (double)(3.0 / 5.0);
    if (init_windows(ncurses_elem)) {
        free(my_cchars);
        return -1;
    }
    ncurses_elem->my_specials = my_cchars;
    return 0;
}

void delete_elem(ncurses_t *ncurses_elem)
{
    free(ncurses_elem->my_specials);
}
