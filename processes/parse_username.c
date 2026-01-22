/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** parse_username
*/

#include "top.h"
#include "garbage_collector.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

static size_t get_name_size(char *usr_buffer)
{
    char *buffer = usr_buffer;
    size_t count = 0;

    while (*buffer != ':') {
        count += 1;
        buffer++;
    }
    return count;
}

static char *get_user_in_buffer(char *uid, int *error)
{
    char *buffer = get_file_buffer(error, UID_PATH, NULL);
    char *usr_buffer = NULL;
    char *username = NULL;
    size_t username_length = 0;

    if (!buffer || !error || *error < 0)
        return NULL;
    usr_buffer = strstr(buffer, uid);
    while (*usr_buffer != '\n' && &(*usr_buffer) != &(*buffer)) {
        usr_buffer--;
    }
    if (&(*usr_buffer) != &(*buffer))
        usr_buffer++;
    username_length = get_name_size(usr_buffer);
    username = strndup(usr_buffer, username_length);
    free(buffer);
    return username;
}

char *get_username(unsigned int uid)
{
    char *default_name = strdup("N/A");
    int local_error = 0;
    char *uid_buffer = safe_alloc(10, &local_error, sizeof(char));
    char *username = NULL;

    if (!uid_buffer || local_error < 0)
        return default_name;
    for (int i = 0; i <= 9; i++)
        uid_buffer[i] = '\0';
    if (sprintf(uid_buffer, "%u:", uid) < 0) {
        pretty_free(1, uid_buffer);
        return default_name;
    }
    username = get_user_in_buffer(uid_buffer, &local_error);
    if (!username || local_error < 0) {
        pretty_free(2, uid_buffer, username);
        return default_name;
    }
    pretty_free(2, uid_buffer, default_name);
    return username;
}
