/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** top_structs
*/

#ifndef TOP_STRUCTS_H_
    #define TOP_STRUCTS_H_
    #include <stddef.h>

typedef enum memory_display
{
    KIB,
    MIB,
    GIB,
    TIB,
    PIB,
    EIB
} memory_display_t;

typedef struct top_flags
{
    double delay;
    int UID;
    size_t frames;
} top_flags_t;

typedef struct system_info
{
    long double clock;
    long double uptime;
    size_t logged_users;
    double *load_average;
    unsigned int *tasks;
    double *cpu_usage;
    long double *ram_usage;
    double *swap_usage;
    memory_display_t ram_display;
} system_info_t;

typedef struct process_info
{
    size_t pid;
    size_t owneruid;
    size_t priority;
    size_t nice_value;
    long double virtual_memory;
    long double resident_memory;
    long double shared_memory;
    char process_status;
    double cpu_usage;
    double ram_usage;
    long double uptime;
    char *pname;
    memory_display_t ram_display;
} process_info_t;

typedef struct top
{
    system_info_t *system;
    process_info_t **process;
} top_t;

#endif /* !TOP_STRUCTS_H_ */
