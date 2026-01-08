/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** garbage_collector
*/

#ifndef GARBAGE_COLLECTOR_H_
    #define GARBAGE_COLLECTOR_H_

typedef enum action
{
    CREATE,
    GET,
    DELETE
} action_t;

typedef struct collector
{
    void *data;
    struct collector *next;
} collector_t;

#endif /* !GARBAGE_COLLECTOR_H_ */
