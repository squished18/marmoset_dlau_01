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

out = error_message("./MessageClassInsertAtHead")
out.return_value = {
	0: "PASS: Inserted packet with identifier 0. Head points to Node with identifier 0.",
	1: "ERROR: Inserted packet with identifier 0. Head does not point to Node with identifier 0.",
	2: "ERROR: Node::Node() did not initialize p_next appropriately",
    6: "ERROR: expected array out of bound"
}
out.parse_return()
exit(out.a)