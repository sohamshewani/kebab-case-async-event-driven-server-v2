#include "event_loop.h"
#include "logging.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

void handle_connection(struct EventLoop *loop, int fd) {
    // Handle connection
    log_info("Connection established");
}

void *server_thread(void *arg) {
    struct EventLoop *loop = (struct EventLoop *)arg;
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        log_error("Failed to create socket");
        return NULL;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        log_error("Failed to bind socket");
        close(server_fd);
        return NULL;
    }

    if (listen(server_fd, 5) == -1) {
        log_error("Failed to listen on socket");
        close(server_fd);
        return NULL;
    }

    while (loop->queue->running) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd == -1) {
            log_error("Failed to accept connection");
            continue;
        }

        handle_connection(loop, client_fd);
        close(client_fd);
    }
    close(server_fd);
    return NULL;
}

int main() {
    struct EventLoop *loop = create_event_loop();
    if (!loop) {
        return 1;
    }

    pthread_t server_thread;
    pthread_create(&server_thread, NULL, server_thread, loop);

    run_event_loop(loop);

    destroy_event_loop(loop);
    pthread_join(server_thread, NULL);

    return 0;
}