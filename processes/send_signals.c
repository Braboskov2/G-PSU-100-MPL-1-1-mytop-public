/*
** EPITECH PROJECT, 2026
** G-PSU-100-MPL-1-1-mytop-4
** File description:
** send_signals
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
#include <signal.h>

int send_signal(long pid, int code)
{
    if (code < 1 || code > 31)
        return 1;
    if ((int)pid == pid)
        if (kill((int)pid, code) < 0)
            return 1;
    return 0;
}
