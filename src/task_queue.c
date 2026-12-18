#include "task_queue.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

struct TaskQueue *create_task_queue(int capacity) {
    struct TaskQueue *queue = malloc(sizeof(struct TaskQueue));
    if (!queue) {
        log_error("Failed to allocate task queue");
        return NULL;
    }

    queue->tasks = malloc(sizeof(struct Task) * capacity);
    if (!queue->tasks) {
        log_error("Failed to allocate tasks");
        free(queue);
        return NULL;
    }

    queue->capacity = capacity;
    queue->size = 0;
    queue->running = true;

    return queue;
}

void destroy_task_queue(struct TaskQueue *queue) {
    free(queue->tasks);
    free(queue);
}

void enqueue_task(struct TaskQueue *queue, void (*func)(void *), void *data) {
    if (queue->size == queue->capacity) {
        log_error("Task queue is full");
        return;
    }

    int index = queue->size++;
    queue->tasks[index].func = func;
    queue->tasks[index].data = data;
}

void *execute_task(void *arg) {
    struct TaskQueue *queue = (struct TaskQueue *)arg;
    while (queue->running) {
        for (int i = 0; i < queue->size; i++) {
            if (queue->tasks[i].func) {
                queue->tasks[i].func(queue->tasks[i].data);
                queue->tasks[i].func = NULL;
                queue->size--;
            }
        }
    }
    return NULL;
}