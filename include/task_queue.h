#ifndef KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_TASK_QUEUE_H
#define KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_TASK_QUEUE_H

#include <pthread.h>
#include <stdbool.h>

#include "defs.h"

struct Task {
    void (*func)(void *);
    void *data;
};

struct TaskQueue {
    struct Task *tasks;
    int capacity;
    int size;
    bool running;
};

struct TaskQueue *create_task_queue(int capacity);
void destroy_task_queue(struct TaskQueue *queue);
void enqueue_task(struct TaskQueue *queue, void (*func)(void *), void *data);
void *execute_task(void *arg);

#endif // KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_TASK_QUEUE_H