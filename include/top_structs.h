/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** top_structs
*/

#ifndef TOP_STRUCTS_H_
    #define TOP_STRUCTS_H_
    #define _XOPEN_SOURCE_EXTENDED
    #include <stdlib.h>
    #include <curses.h>
typedef enum memory_display
{
    KIB,
    MIB,
    GIB,
    TIB,
    PIB,
    EIB
} memory_display_t;

typedef enum time_display
{
    BASIC,
    DAYS,
    MINUTES
} time_display_t;

typedef enum command
{
    NONE,
    DELAY,
    KILL
} command_t;

typedef struct top_time
{
    int hour;
    int min;
    int sec;
    time_display_t type;
} top_time_t;

typedef struct top_flags
{
    double delay;
    int UID;
    long frames;
} top_flags_t;

typedef struct system_info
{
    top_time_t current_time;
    top_time_t uptime;
    size_t logged_users;
    double *load_average;
    unsigned int *tasks;
    long long *cpu_ticks;
    double *cpu_usage;
    long long *ram_usage;
    long long *swap_usage;
    memory_display_t ram_display;
} system_info_t;

typedef struct process_info
{
    long pid;
    unsigned int owneruid;
    long priority;
    long nice_value;
    long long virtual_memory;
    long long resident_memory;
    long long shared_memory;
    char process_status;
    double cpu_usage;
    double ram_usage;
    top_time_t uptime;
    char *pname;
    memory_display_t ram_display;
} process_info_t;

typedef struct ncurses
{
    WINDOW *sysinfo;
    double sysratio;
    WINDOW *process;
    double prcratio;
    cchar_t *my_specials;
} ncurses_t;

typedef struct top
{
    command_t command;
    system_info_t *system;
    process_info_t **process;
    int process_count;
} top_t;

#endif /* !TOP_STRUCTS_H_ */
