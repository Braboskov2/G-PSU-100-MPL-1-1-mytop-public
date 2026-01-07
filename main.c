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

static void assign_delay(top_flags_t *flags, int *error, char *delay)
{
    char *delay_buff = delay;

    while (*delay_buff) {
        if ((*delay_buff < '0' || *delay_buff > '9') &&
            *delay_buff != '.') {
            *error = -1;
            return;
        }
        delay_buff++;
    }
    flags->delay = atof(delay);
    return;
}

static void assign_frames(top_flags_t *flags, int *error, char *frames)
{
    char *frame_buff = frames;

    while (*frame_buff) {
        if (*frame_buff < '0' || *frame_buff > '9') {
            *error = -1;
            return;
        }
        frame_buff++;
    }
    flags->frames = atol(frames);
    return;
}

// Function to parse passwd file under
static char *get_file_buffer(int *error, char *path)
{
    return NULL;
}

// Need to add get_file_buffer() function to parse /etc/passwd
static void assign_user(top_flags_t *flags, int *error, char *username)
{
    char *passwd_buff = get_file_buffer(error, UID_PATH);
    char *username_buff;

    if (*error < 0)
        return;
    username_buff = strstr(passwd_buff, username);
    if (!username_buff) {
        *error = -1;
        return;
    }
    username_buff += (strlen(username) + 3);
    flags->UID = atoi(username_buff);
    if (passwd_buff)
        free(passwd_buff);
    return;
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

static int flags_handler(top_flags_t *flags, int *error, int ac, char **av)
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
    printf("Delay: %lf\nUID: %d\nFrames: %ld\n", flags.delay,
        flags.UID, flags.frames);
    return 0;
}
