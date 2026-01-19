/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** ncurses_on_off.c
*/
#include <locale.h>
#include <ncursesw/curses.h>

int curses_on(void)
{
    if (!setlocale(LC_ALL, "en_US.UTF-8"))
        return 1;
    if (!initscr())
        return 1;
    timeout(100);
    if (cbreak() || noecho() || curs_set(0) || keypad(stdscr, TRUE))
        return 1;
    return 0;
}

int curses_off(void)
{
    if (nocbreak() || echo() || curs_set(1) || keypad(stdscr, FALSE))
        return 1;
    if (notimeout(stdscr, FALSE) || erase() || refresh())
        return 1;
    if (endwin())
        return 1;
    return 0;
}
