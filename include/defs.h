#ifndef KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_DEFS_H
#define KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_DEFS_H

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_CONNECTIONS 1024
#define MAX_EVENTS 1024

typedef enum { EV_READ, EV_WRITE, EV_ERROR } Event;

#endif // KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_DEFS_H