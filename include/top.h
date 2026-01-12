/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** top
*/

#ifndef TOP_H_
    #define TOP_H_
    #define UID_PATH "/etc/passwd"
    #define UPTIME_PATH "/proc/uptime"
    #include "top_structs.h"
    #include "garbage_collector.h"

int log_error(char *message);
void *safe_alloc(size_t size, int *error, size_t type);
void pretty_free(size_t count, ...);

int handle_h_flag(void);
int flags_handler(top_flags_t *flags, int *error, int ac, char **av);

char *get_file_buffer(int *error, char *path, collector_t **collector);

void assign_user(top_flags_t *flags, int *error,
    char *username, collector_t **collector);
void assign_delay(top_flags_t *flags, int *error, char *delay);
void assign_frames(top_flags_t *flags, int *error, char *frames);
#endif /* !TOP_H_ */
