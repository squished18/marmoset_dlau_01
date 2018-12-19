#!/usr/bin/env python
#MessageScrambled.py

from MessageTest import gen_shuffled_transmission, cleanup, get_output, get_output_threaded, ReadPipeThread
from subprocess import Popen, PIPE
import time
import threading
import Queue

def read_output_pipe(pipe, queue) :
    while not getattr(read_test_output_thread, "stop"):
        from_pipe = pipe.readline()
        queue.put(from_pipe)

transmission = ""
for x in range(10):
    test_output_buffer_write = open("test_out_buffer", "wb+")
    test_output_buffer_read = open("test_out_buffer", "rU")

    canonical_output_buffer_write = open("canonical_out_buffer", "wb+")
    canonical_output_buffer_read = open("canonical_out_buffer", "rU")

    transmission = gen_shuffled_transmission()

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
            out_test += cproc_test_out
            if cproc_test_out == "TIME_OUT":
                print "FAILED: Timed out - did not receive output"
                cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread)
                exit(1)
            cproc_canonical_out = get_output_threaded(canonical_output_queue)
            out_canonical += cproc_canonical_out

    time.sleep(0.1)
    cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread)

    out_canonical = out_canonical[:len(out_canonical) - 2]

    if not out_canonical in out_test or not out_test[len(out_test) - 1] == "\n":
        test_passed = 0
        print "FAILED test " + str(x + 1) + " out of 10: Message submitted in randomized order. " + str(len(transmission) - 2) + " packets. Output at end. Expected output did not match: "
        for line in transmission:
            print line + "<br>"
        print "Expected Output: "
        print out_canonical + "\n"
        exit(1)

print "PASSED: Message submitted in randomized order. " + str(len(transmission) - 2)  + " packets. Output at end. Expected output matched: "
for line in transmission:
    print line + "<br>"
print "Expected Output: "
print out_canonical + "\n"
exit(0)
