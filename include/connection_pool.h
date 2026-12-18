#ifndef KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_CONNECTION_POOL_H
#define KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_CONNECTION_POOL_H

#include <pthread.h>
#include <sys/socket.h>
#include <unistd.h>

#include "defs.h"

struct Connection {
    int socket;
    struct sockaddr_in addr;
    bool active;
};

struct ConnectionPool {
    struct Connection *connections;
    int size;
    int active_count;
};

struct ConnectionPool *create_connection_pool(int size);
void destroy_connection_pool(struct ConnectionPool *pool);
int get_connection(struct ConnectionPool *pool);
void release_connection(struct ConnectionPool *pool, int index);

#endif // KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_CONNECTION_POOL_H