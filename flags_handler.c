/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** flags_handler
*/

#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

int handle_h_flag(void)
{
    int value = printf("USAGE\n\t./my_top -h\n\t./my_top [[-Udn] <arg>]\n"
        "\nFLAGS\n\tU <username> : filter only by user <username>\n"
        "\td <seconds[.cents]> : delay between each refresh "
        "(3secs by default)\n\tn <frames> : number of frames before"
        " closing program (unlimited by default)\n");

    return (value < 244) ? 84 : 0;
}

static void single_flag_handler(top_flags_t *flags,
    int *error, char flag, char *value)
{
    switch (flag) {
        case 'U':
            return assign_user(flags, error, value);
        case 'd':
            return assign_delay(flags, error, value);
        case 'n':
            return assign_frames(flags, error, value);
        default:
            *error = -1;
            return;
    }
}

int flags_handler(top_flags_t *flags, int *error, int ac, char **av)
{
    for (int i = 0; i < ac; i++) {
        if (!av[i] || strlen(av[i]) != 2 || av[i][0] != '-' ||
            !av[i + 1] || av[i + 1] == NULL) {
            *error = -1;
            break;
        }
        single_flag_handler(flags, error, av[i][1], av[i + 1]);
        i += 1;
        if (*error < 0)
            break;
    }
    return 1;
}
