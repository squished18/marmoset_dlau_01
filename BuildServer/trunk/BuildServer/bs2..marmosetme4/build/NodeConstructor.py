#!/usr/bin/env python
# MessageClassConstructor.py
# Written by Eiston Wei

#test: public

import re
import os
import signal
import time
import threading
import subprocess
from subprocess import Popen, PIPE
from ParseError import error_message

out = error_message("./NodeConstructor")
out.return_value = {
	0: "PASS: Node::Node() initializes all three private member variables.",
	1: "ERROR: Node::Node() - private member variable values did not match constructor parameters.",
	2: "ERROR: Node::Node() did not initialize p_next appropriately",
    6: "ERROR: expected array out of bound"
}
out.parse_return()
exit(out.a)