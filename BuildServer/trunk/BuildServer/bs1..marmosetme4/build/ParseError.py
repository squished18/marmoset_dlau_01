#!/usr/bin/env python
# NodeConstructor.py
import os
import signal
import re
import time
import threading
from subprocess import Popen, PIPE

class error_message:
    def __init__(self, file_name):
        input = [file_name]
        cproc = Popen(input, shell=True, stdin=PIPE, stdout=PIPE, stderr=PIPE, bufsize=0, universal_newlines=True)
        out, err = cproc.communicate()
        cproc.wait()
        self.a = cproc.returncode
        self.out = out

        self.return_value = {
            0: "PASS: Message with N packet inserted and then deallocated, statically and dynamically. No segmentation faults or memory leaks detected.",
            1: "ERROR: Message with N packet inserted and then deallocated, statically and dynamically. Memory leak detected. Check constructors, destructors, and insert() member functions.",
            2: "ERROR: segmentation fault."
        }
        self.default_message = "ERROR: segmentation fault"
        

    def parse_return (self):

        for line in self.out.split('\n'):
            print (line + "<br>")

        print (self.return_value.get(self.a, self.default_message))