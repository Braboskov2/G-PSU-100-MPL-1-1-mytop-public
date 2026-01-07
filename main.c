/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** main
*/
#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

static int handle_h_flag(void)
{
    printf("USAGE\n\t./my_top -h\n\t./my_top [[-Udn] <arg>]\n"
        "\nFLAGS\n\tU <username> : filter only by user <username>\n"
        "\td <seconds[.cents]> : delay between each refresh "
        "(3secs by default)\n\tn <frames> : number of frames before"
        " closing program (unlimited by default)\n");
    return 0;
}

static int flags_handler(top_flags_t *flags, int *error, int ac, char **av)
{
    for (int i = 0; i < ac; i++) {
        if (!av[i] || strlen(av[i]) != 2 || av[i][0] != '-') {
            *error = -1;
            break;
        }
        // add function to check each flag separately with a switch && modifying arg if it's ok
        i += 1;
        if (*error < 0)
            break;
    }
    return 1;
}

int main(int ac, char **av)
{
    top_flags_t flags = {3.0, -1, 0};
    int error = 0;

    if (ac == 2 && !strcmp(av[1], "-h"))
        return handle_h_flag();
    if ((ac - 1) % 2 != 0)
        return log_error("Wrong arguments passed, use -h for more info\n");
    if (ac - 1 != 0)
        if (flags_handler(&flags, &error, ac - 1, &av[1]) && error < 0)
            return log_error("A problem occured while parsing flags\n");
    return 0;
}
