#include "connection_pool.h"
#include "defs.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct ConnectionPool *create_connection_pool(int size) {
    struct ConnectionPool *pool = malloc(sizeof(struct ConnectionPool));
    if (!pool) {
        log_error("Failed to allocate connection pool");
        return NULL;
    }

    pool->connections = malloc(sizeof(struct Connection) * size);
    if (!pool->connections) {
        log_error("Failed to allocate connections");
        free(pool);
        return NULL;
    }

    pool->size = size;
    pool->active_count = 0;

    return pool;
}

void destroy_connection_pool(struct ConnectionPool *pool) {
    free(pool->connections);
    free(pool);
}

int get_connection(struct ConnectionPool *pool) {
    for (int i = 0; i < pool->size; i++) {
        if (!pool->connections[i].active) {
            pool->connections[i].active = true;
            pool->active_count++;
            return i;
        }
    }
    return -1;
}

void release_connection(struct ConnectionPool *pool, int index) {
    pool->connections[index].active = false;
    pool->active_count--;
}

void *connection_pool_thread(void *arg) {
    struct ConnectionPool *pool = (struct ConnectionPool *)arg;
    while (true) {
        // Simulate connection handling
        sleep(1);
    }
    return NULL;
}