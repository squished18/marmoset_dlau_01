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

out = error_message("./MessageClassListOrdered")
out.return_value = {
	0: "PASS: Nodes in linked list in ascending order according to identifier.",
	1: "ERROR: Node order in linked list is not in ascending order according to identifier.",
	2: "ERROR: Node::Node() did not initialize p_next appropriately",
    6: "ERROR: expected array out of bound"
}
out.parse_return()
exit(out.a)