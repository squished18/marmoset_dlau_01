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

out = error_message("./MessageClassConstructor")
out.return_value = {
	0: "PASS: Message::Message initializes the head pointer to nullptr.",
	1: "ERROR: Message::Message does not initialize the head pointer to nullptr.",
	2: "ERROR: Unexpected exception."
}
out.parse_return()
exit(out.a)