/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** ncurses_on_off.c
*/
#include <locale.h>
#include <ncursesw/curses.h>

void curses_on(void)
{
    setlocale(LC_ALL, "en_US.UTF-8");
    initscr();
    timeout(100);
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void curses_off(void)
{
    curs_set(1);
    keypad(stdscr, FALSE);
    echo();
    nocbreak();
    erase();
    refresh();
    endwin();
}
