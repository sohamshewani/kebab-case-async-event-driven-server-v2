#include "event_loop.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>

struct EventLoop *create_event_loop() {
    struct EventLoop *loop = malloc(sizeof(struct EventLoop));
    if (!loop) {
        log_error("Failed to allocate event loop");
        return NULL;
    }

    loop->epoll_fd = epoll_create1(0);
    if (loop->epoll_fd == -1) {
        log_error("Failed to create epoll");
        free(loop);
        return NULL;
    }

    loop->events = malloc(sizeof(struct epoll_event) * MAX_EVENTS);
    if (!loop->events) {
        log_error("Failed to allocate events");
        close(loop->epoll_fd);
        free(loop);
        return NULL;
    }

    loop->pool = create_connection_pool(MAX_CONNECTIONS);
    if (!loop->pool) {
        log_error("Failed to create connection pool");
        close(loop->epoll_fd);
        free(loop->events);
        free(loop);
        return NULL;
    }

    loop->queue = create_task_queue(MAX_CONNECTIONS);
    if (!loop->queue) {
        log_error("Failed to create task queue");
        close(loop->epoll_fd);
        free(loop->events);
        destroy_connection_pool(loop->pool);
        free(loop);
        return NULL;
    }

    return loop;
}

void destroy_event_loop(struct EventLoop *loop) {
    close(loop->epoll_fd);
    free(loop->events);
    destroy_connection_pool(loop->pool);
    destroy_task_queue(loop->queue);
    free(loop);
}

void add_fd_to_loop(struct EventLoop *loop, int fd, Event event) {
    struct epoll_event ev = {
        .events = event,
        .data.fd = fd
    };
    epoll_ctl(loop->epoll_fd, EPOLL_CTL_ADD, fd, &ev);
}

void remove_fd_from_loop(struct EventLoop *loop, int fd) {
    epoll_ctl(loop->epoll_fd, EPOLL_CTL_DEL, fd, NULL);
}

void run_event_loop(struct EventLoop *loop) {
    while (loop->queue->running) {
        int num_events = epoll_wait(loop->epoll_fd, loop->events, MAX_EVENTS, -1);
        if (num_events == -1) {
            log_error("epoll_wait failed");
            continue;
        }

        for (int i = 0; i < num_events; i++) {
            int fd = loop->events[i].data.fd;
            Event event = loop->events[i].events & (EPOLLIN | EPOLLOUT);
            switch (event) {
                case EV_READ:
                    // Handle readable events
                    break;
                case EV_WRITE:
                    // Handle writable events
                    break;
                default:
                    // Handle errors
                    break;
            }
        }
    }
}