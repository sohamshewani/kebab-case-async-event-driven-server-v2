#ifndef KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_EVENT_LOOP_H
#define KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_EVENT_LOOP_H

#include <unistd.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include "defs.h"
#include "logging.h"
#include "connection_pool.h"
#include "task_queue.h"

struct EventLoop {
    int epoll_fd;
    struct epoll_event *events;
    struct ConnectionPool *pool;
    struct TaskQueue *queue;
};

struct EventLoop *create_event_loop();
void destroy_event_loop(struct EventLoop *loop);
void add_fd_to_loop(struct EventLoop *loop, int fd, Event event);
void remove_fd_from_loop(struct EventLoop *loop, int fd);
void run_event_loop(struct EventLoop *loop);

#endif // KEBAB_CASE_ASYNC_EVENT_DRIVEN_SERVER_EVENT_LOOP_H