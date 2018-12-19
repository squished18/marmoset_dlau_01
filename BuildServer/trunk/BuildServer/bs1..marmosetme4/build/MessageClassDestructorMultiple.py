#!/usr/bin/env python
# MessageClassConstructor.py
# Written by Shirley Lyu

#test: public

import re
import os
import signal
import time
import threading
import subprocess
from subprocess import Popen, PIPE
from ParseError import error_message

out = error_message("./MessageClassDestructorMultiple")
out.return_value = {
	0: "PASS: Message with N packet inserted and then deallocated, statically and dynamically. No segmentation faults or memory leaks detected.",
	1: "ERROR: Message with N packet inserted and then deallocated, statically and dynamically. Memory leak detected. Check constructors, destructors, and insert() member functions.",
	2: "ERROR: Unexpected exception."
}
out.parse_return()
exit(out.a)