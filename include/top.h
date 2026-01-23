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
    #define PROC_FOLDER "/proc/"
    #define FILE_STATUS "/proc/%s/status"
    #define FILE_STAT "/proc/%s/stat"
    #define PID_FOLDER "/proc/%s"
    #define LOAD_PATH "/proc/loadavg"
    #define CPU_PATH "/proc/stat"
    #define MEM_PATH "/proc/meminfo"
    #include "top_structs.h"
    #include "garbage_collector.h"
    #define UPMIN(top) (top->system->uptime.min)
    #define UPHOUR(top) (top->system->uptime.hour)
    #define CURRHOUR(top) (top->system->current_time.hour)
    #define CURRMIN(top) (top->system->current_time.min)
    #define CURRSEC(top) (top->system->current_time.sec)
    #define UPTYPE(top) (top->system->uptime.type)
    #define CURRUSERS(top) (top->system->logged_users)
    #define LOAD1(top) (top->system->load_average[0])
    #define LOAD5(top) (top->system->load_average[1])
    #define LOAD15(top) (top->system->load_average[2])
    #define ENUMRAM(top) (top->system->ram_display)
    #define TOUNIT(value, top) (value / pow(1024, ENUMRAM(top)))
    #define RAMUSE(top) (top->system->ram_usage)
    #define SWAPUSE(top) (top->system->swap_usage)
    #define RAMUNI(top) (top->system->ram_display)
    #define PROCS(top) (top->process)

int log_error(char *message);
void *safe_alloc(size_t size, int *error, size_t type);
void pretty_free(size_t count, ...);

int handle_h_flag(void);
int flags_handler(top_flags_t *flags, int *error, int ac, char **av);

size_t get_file_size(int *error, char *path);
char *get_file_buffer(int *error, char *path, collector_t **collector);
char *get_system_file(int *error, char *path);
char *init_status_buffer(char *pid, int *error, collector_t **collector);
char *init_stat_buffer(char *pid, int *error, collector_t **collector);
char *init_user_buffer(char *pid, int *error, collector_t **collector);

void assign_user(top_flags_t *flags, int *error,
    char *username, collector_t **collector);
void assign_delay(top_flags_t *flags, int *error, char *delay);
void assign_frames(top_flags_t *flags, int *error, char *frames);

double *init_load(int *error);
void update_load(double **load, int *error);

unsigned int *init_tasks(int *error);
void update_tasks(unsigned int **tasks, int *error);

char **get_current_process(char *pathfile, int *error,
    collector_t **collector, int *size);
int file_count(char *pathfile);

void update_uptime(top_time_t *values, int *error);
void update_clock(top_time_t *values);

int get_active_users(void);
char *get_username(unsigned int uid);

double *update_cpu_ticks(long long **snapshot, int *error);
long long *init_cpu_ticks(int *error);

int send_signal(long pid, int code);

long long *init_mem(int *error);
void update_mem(long long **mem, int *error);
void update_swap(long long **swap, int *error);

void update_system(system_info_t **sys_info, int *error);
system_info_t *init_system(int *error);
void delete_system(system_info_t *sys);

void update_status_info(process_info_t **tasks, char *pid_path, int *error);

void update_stats_info(process_info_t **tasks, char *pid_path, int *error);

void update_process_mem(process_info_t **task);

process_info_t **init_processes(int *error, int *size);
void update_processes(process_info_t ***processes, int *error, int *size);
void delete_processes(process_info_t **process, int *size);

top_t *init_specs(int *error);
void update_specs(top_t **top, int *error);
void delete_specs(top_t **top);

int curses_on(void);
int curses_off(void);

void print_times_load(WINDOW *win, top_t *top, int x, int y);
void print_tasks(WINDOW *win, top_t *top, int x, int y);
void print_cpu_use(WINDOW *win, top_t *top, int x, int y);
void print_ram(WINDOW *win, top_t *top, int x, int y);
void print_cmd_line(WINDOW *win, top_t *top, int x, int y);
void print_processes(WINDOW *win, top_t *top, int x, int y);

    #ifdef BONUS

int init_elem(ncurses_t *ncurses_elem);
void update_terminal(ncurses_t *ncurses_elem, top_t *top);
void delete_elem(ncurses_t *ncurses_elem);

    #else

void update_terminal(top_t *top);

    #endif /* BONUS */
#endif /* !TOP_H_ */
