#!/usr/bin/env python

# zipFiles.py
# written by David Lau

import os

os.system("rm Message.cpp")
os.system("zip marmoset.zip *.py *.cpp Message.h Message_public.h test.properties Makefile -r MemCheck")
