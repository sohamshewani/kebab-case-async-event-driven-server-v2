all: build

build: src/main
	g++ -o kebab-case-async-event-driven-server src/main -Iinclude -Lsrc -ldefs -llogging -lconnection_pool -ltask_queue -levent_loop

clean:
	rm -f kebab-case-async-event-driven-server

test:
	python3 -m unittest tests/test_event_loop.py
	python3 -m unittest tests/test_connection_pool.py
	python3 -m unittest tests/test_task_queue.py

src/main: include/defs.h include/logging.h include/connection_pool.h include/task_queue.h include/event_loop.h src/defs.c src/logging.c src/connection_pool.c src/task_queue.c src/event_loop.c src/server.c
	g++ -o $@ $^ -Iinclude -Lsrc -ldefs -llogging -lconnection_pool -ltask_queue -levent_loop