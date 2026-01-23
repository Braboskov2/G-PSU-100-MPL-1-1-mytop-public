/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** print_processes
*/
#include "top.h"
#include "string.h"

static char *get_formated_username(unsigned int owneruid)
{
    char *user = get_username(owneruid);
    char *temp = user;

    if (strlen(temp) > 8) {
        user = strndup(temp, 8);
        user[7] = '+';
        free(temp);
    }
    return user;
}

static void print_process(WINDOW *win, top_t *top, char *user, int curr)
{
    wprintw(win, "%7li %-8s %3li %3li %7lld %6lli %6lli %c %5s %5.1f %9s "
        "%-s", PROCS(top)[curr]->pid, user, PROCS(top)[curr]->priority,
        PROCS(top)[curr]->nice_value, PROCS(top)[curr]->virtual_memory,
        PROCS(top)[curr]->resident_memory, PROCS(top)[curr]->shared_memory,
        PROCS(top)[curr]->process_status, "0.0",
        PROCS(top)[curr]->ram_usage, "0:00.00", PROCS(top)[curr]->pname);
}

static void print_lines_proc(WINDOW *win, top_t *top, int x, int y)
{
    int line = 1;
    char *user = NULL;

    if (wmove(win, y + line, x))
        return;
    for (size_t curr = 0; curr < top->process_count; curr++) {
        if (line > LINES - y - 1)
            break;
        if (!PROCS(top)[curr])
            continue;
        user = get_formated_username(PROCS(top)[curr]->owneruid);
        print_process(win, top, user, curr);
        free(user);
        line++;
        wmove(win, y + line, x);
    }
}

void print_processes(WINDOW *win, top_t *top, int x, int y)
{
    int n = 0;

    if (wmove(win, y, x))
        return;
    wattron(win, COLOR_PAIR(2));
    wprintw(win, "%7s %-8s %3s %3s %7s %6s %6s %c %5s %5s %9s %n",
        "PID", "USER", "PR", "NI", "VIRT", "RES", "SHR", 'S', "%CPU",
        "%MEM", "TIME+", &n);
    wprintw(win, "%-*s", COLS - n, "COMMAND");
    wattroff(win, COLOR_PAIR(2));
    print_lines_proc(win, top, x, y);
}
