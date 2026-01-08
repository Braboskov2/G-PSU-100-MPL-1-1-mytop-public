/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parser_params
*/

#include "garbage_collector.h"
#include "top.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

static int is_valid_username(char *username)
{
    char *username_buff = username;

    while (*username_buff) {
        if ((*username_buff < 'a' || *username_buff > 'z') &&
            (*username_buff < '0' || *username_buff > '9') &&
            *username_buff != '-' && *username_buff != '_')
            return 0;
        username_buff++;
    }
    return 1;
}

static char *ajust_username(int *error, char *initial)
{
    int username_size = strlen(initial);
    char *final;

    if (username_size <= 0 || !is_valid_username(initial)) {
        *error = -1;
        return NULL;
    }
    final = (char *)safe_alloc(username_size + 1, error, 1);
    if (*error < 0)
        return NULL;
    for (int i = 0; i < username_size; i++)
        final[i] = initial[i];
    final[username_size] = ':';
    final[username_size + 1] = '\0';
    return final;
}

static int is_username(char *username_buffer, char *buffer)
{
    if (username_buffer == buffer)
        return 1;
    username_buffer--;
    if (*username_buffer == '\n')
        return 1;
    return 0;
}

void assign_user(top_flags_t *flags, int *error, char *username)
{
    char *passwd_buff = get_file_buffer(error, UID_PATH);
    char *username_formatted = ajust_username(error, username);
    char *username_buff;

    if (*error < 0) {
        pretty_free(2, passwd_buff, username_formatted);
        return;
    }
    username_buff = strstr(passwd_buff, username_formatted);
    if (!username_buff || !is_username(username_buff, passwd_buff)) {
        pretty_free(2, username_formatted, passwd_buff);
        *error = -1;
        return;
    }
    username_buff += (strlen(username) + 3);
    flags->UID = atoi(username_buff);
    pretty_free(2, passwd_buff, username_formatted);
    return;
}

void assign_frames(top_flags_t *flags, int *error, char *frames)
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

void assign_delay(top_flags_t *flags, int *error, char *delay)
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
