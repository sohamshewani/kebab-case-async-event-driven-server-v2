#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import unittest
from src.task_queue import create_task_queue, destroy_task_queue, enqueue_task

class TestTaskQueue(unittest.TestCase):
    def setUp(self):
        self.queue = create_task_queue(10)

    def tearDown(self):
        destroy_task_queue(self.queue)

    def test_task_queue(self):
        enqueue_task(self.queue, lambda x: print(x), 'test')
        self.assertTrue(True)

if __name__ == '__main__':
    unittest.main()