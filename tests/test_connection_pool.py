#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import unittest
from src.connection_pool import create_connection_pool, destroy_connection_pool, get_connection, release_connection

class TestConnectionPool(unittest.TestCase):
    def setUp(self):
        self.pool = create_connection_pool(10)

    def tearDown(self):
        destroy_connection_pool(self.pool)

    def test_connection_pool(self):
        index = get_connection(self.pool)
        self.assertTrue(index >= 0)
        release_connection(self.pool, index)
        self.assertTrue(True)

if __name__ == '__main__':
    unittest.main()