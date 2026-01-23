/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_cmd_line
*/
#include "top.h"

void print_cmd_line(WINDOW *win, top_t *top, int x, int y)
{
    if (wmove(win, y, x))
        return;
    wprintw(win, "%-*s", COLS, "");
}
