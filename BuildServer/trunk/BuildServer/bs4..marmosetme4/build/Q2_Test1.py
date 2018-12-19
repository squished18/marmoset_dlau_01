#!/usr/bin/env python

import subprocess

from subprocess import Popen, PIPE
from sys import exit

cproc = subprocess.Popen(["java","TestDriver"], stdin=PIPE, stdout=PIPE, stderr=PIPE)
out, err = cproc.communicate("10 20 30 40 50 60 70 80 90 100")

line = out.split("\n")
line = line[0].split(" ")
print line
if (line[4] == 550):
	print "pass"
	exit(0)
else:
	print "fail"
	exit(1)
