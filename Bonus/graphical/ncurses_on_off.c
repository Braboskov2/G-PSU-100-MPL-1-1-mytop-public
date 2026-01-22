/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** ncurses_on_off.c
*/
#include <locale.h>
#include <curses.h>

int curses_on(void)
{
    if (!setlocale(LC_ALL, "en_US.UTF-8"))
        return 1;
    if (!initscr())
        return 1;
    if (start_color() || use_default_colors() ||
        init_pair(2, COLOR_BLACK, COLOR_WHITE) ||
        init_pair(1, COLOR_WHITE, COLOR_BLACK))
        return 1;
    timeout(1);
    if (cbreak() || noecho() || keypad(stdscr, TRUE))
        return 1;
    curs_set(0);
    return 0;
}

int curses_off(void)
{
    if (nocbreak() || echo() || keypad(stdscr, FALSE))
        return 1;
    if (notimeout(stdscr, FALSE) || erase() || refresh())
        return 1;
    if (endwin())
        return 1;
    curs_set(1);
    return 0;
}
