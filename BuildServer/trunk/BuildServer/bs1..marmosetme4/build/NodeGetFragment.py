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

out = error_message("./NodeGetFragment")
out.return_value = {
	0: "PASS: Node::get_fragment() returns value of private member variable.",
	1: "ERROR: Node::get_fragment() does not return value of private member variable.",
	2: "ERROR: Node::Node() did not initialize p_next appropriately",
    6: "ERROR: expected array out of bound"
}
out.parse_return()
exit(out.a)