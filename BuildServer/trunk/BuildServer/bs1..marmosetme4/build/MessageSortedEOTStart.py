#!/usr/bin/env python
# MessageSortedEOTStart

import sys
from MessageTest import gen_eot_start_transmission, cleanup, get_output, get_output_threaded, ReadPipeThread
from subprocess import Popen, PIPE
import time
import threading
import Queue

def read_output_pipe(pipe, queue) :
    while not getattr(read_test_output_thread, "stop"):
        from_pipe = pipe.readline()
        queue.put(from_pipe)

out_canonical_lines = []
out_test_lines = []

for x in range(10):
    transmission = gen_eot_start_transmission()

    test_output_buffer_write = open("test_out_buffer", "wb+")
    test_output_buffer_read = open("test_out_buffer", "rU")

    canonical_output_buffer_write = open("canonical_out_buffer", "wb+")
    canonical_output_buffer_read = open("canonical_out_buffer", "rU")

    input_test = ["./Message"]
    cproc_test = Popen(input_test, shell=True, stdin=PIPE, stdout=PIPE, stderr=PIPE, bufsize=0, universal_newlines=True)
    test_output_queue = Queue.Queue()
    read_test_output_thread = ReadPipeThread(t=read_output_pipe, cprocs=(cproc_test.stdout, test_output_queue))
    read_test_output_thread.start()

    input_canonical = ["./Message_Canonical"]
    cproc_canonical = Popen(input_canonical, shell=True, stdin=PIPE, stdout=PIPE, stderr=PIPE, bufsize=0, universal_newlines=True)
    canonical_output_queue = Queue.Queue()
    read_canonical_output_thread = ReadPipeThread(t=read_output_pipe, cprocs=(cproc_canonical.stdout, canonical_output_queue))
    read_canonical_output_thread.start()
    out_test = ""
    out_canonical = ""
    for line in transmission:
        cproc_test.stdin.write(line + "\n")
        cproc_canonical.stdin.write(line + "\n")
        if str(-1) in line:
            cproc_test_out = get_output_threaded(test_output_queue)
            out_test += (cproc_test_out + "\n")
            if cproc_test_out == "TIME_OUT":
                print "FAILED: Timed out - did not receive output"
                cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread)
                exit(1)
            cproc_canonical_out = get_output_threaded(canonical_output_queue)
            out_canonical += (cproc_canonical_out + "\n")

    time.sleep(0.1)
    
    out_test_lines = out_test.split("\n")

    out_canonical = out_canonical[:len(out_canonical) - 2]

    out_canonical_lines = out_canonical.split("\n")

    cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread)

    if not out_test_lines[0] in out_canonical_lines[0]:
        print "FAILED: Single EOT packet inserted and then printed. Expected output did not match. Expected Output:"
        print out_canonical_lines[0].strip(" ")
        cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread)
        exit(1)

    for i in range(0, len(out_canonical_lines)):
        if not out_test_lines[i] in out_canonical_lines[i]:
            print "FAILED test " + str(x + 1) + " out of 10: Message submitted in order. " + str(len(transmission) - 4) + " packets. Output at end. Expected output did not match: "
            for line in transmission:
                print line + "<br>"
            print "Expected output: "
            for index in range(len(out_canonical_lines)):
                if index == len(out_canonical_lines) - 1:
                    print out_canonical_lines[index].strip(" ") + "\n"
                else:
                    print out_canonical_lines[index].strip(" ")
            exit(1)
        
print "PASSED: Message submitted in order. " + str(len(transmission) - 4)  + " packets. Output at end. Expected output matched: "
for line in transmission:
    print line + "<br>"
print "Expected output:"
for index in range(len(out_canonical_lines)):
    if index == len(out_canonical_lines) - 1:
        print out_canonical_lines[index].strip(" ") + "\n"
    else:
        print out_canonical_lines[index].strip(" ")
exit(0)
