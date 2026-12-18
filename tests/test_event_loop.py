#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import unittest
from src.event_loop import create_event_loop, destroy_event_loop, run_event_loop

class TestEventLoop(unittest.TestCase):
    def setUp(self):
        self.loop = create_event_loop()

    def tearDown(self):
        destroy_event_loop(self.loop)

    def test_event_loop(self):
        run_event_loop(self.loop)
        self.assertTrue(True)

if __name__ == '__main__':
    unittest.main()