#!/usr/bin/env python
# MessageParser.py

import random
import re
from Message import MESSAGE
import os
import signal
import time
import threading
import Queue
from subprocess import Popen, PIPE

class ReadPipeThread(threading.Thread):
    def __init__(self, t, cprocs):
        super(ReadPipeThread, self).__init__(target = t, args = (cprocs[0], cprocs[1]))
        self.stop = 0

def cleanup(cproc_test, cproc_canonical, read_test_output_thread, read_canonical_output_thread):
    cproc_test.stdin.write("-2\n")
    cproc_canonical.stdin.write("-2\n")
    os.remove("test_out_buffer")
    os.remove("canonical_out_buffer")
    read_test_output_thread.stop = 1
    read_canonical_output_thread.stop = 1

def get_output_threaded(output_queue) :
    output_string = ""
    start_time = time.time()

    try_output = Queue.Empty
    while (try_output == Queue.Empty and (time.time() - start_time < 0.5)) :
        try :
            try_output = output_queue.get(False)
            output_string = output_string + try_output
        except Queue.Empty :
            pass

    if try_output == Queue.Empty :
        return "TIME_OUT"
    else :
        return output_string

def get_output(output_buffer):
    output_read = ""
    time_out = False
    start_time = time.time()
    time.sleep(0.1)
    while (len(output_read) < 1 and not time_out):
        output_read = output_buffer.read()
        if (time.time() - start_time > 1.0):
            time_out = True
            output_read = "TIME_OUT"
    return output_read


def gen_message_snippet():
    start_word_index = MESSAGE.find(" ", random.randint(0, 14500))
    end_word_index = MESSAGE.find(" ", start_word_index + random.randint(100, 600), len(MESSAGE))
    message_snippet = MESSAGE[start_word_index:end_word_index]
    if message_snippet == "":
        gen_message_snippet()
    message_snippet = message_snippet.replace("\n", "")
    return message_snippet

def gen_packets(message_snippet):
    packets = message_snippet.split(" ")
    packets.pop(0)
    return packets
    
def gen_transmission():
    message_snippet = gen_message_snippet()
    packets = gen_packets(message_snippet)
    transmission = ["0 " + packets[0]]
    for x in range (1, len(packets)):
        transmission.append(str(x) + " " + packets[x])
    return transmission

def gen_normal_transmission():
    transmission = gen_transmission()
    transmission.append(str(len(transmission)) + " EOT")
    transmission.append(str(-1))
    return transmission

def gen_shuffled_transmission():
    transmission = gen_transmission()
    random.shuffle(transmission)
    transmission.append(str(len(transmission)) + " EOT")
    transmission.append(str(-1))
    return transmission

def gen_empty_transmission():
    transmission = ["0 EOT", "-1"]
    return transmission

def gen_eot_start_transmission():
    transmission = gen_transmission()
    transmission.insert(0, str(len(transmission)) + " EOT")
    index = random.randint(1, len(transmission) - 1)
    transmission.insert(index, str(-1))
    transmission.insert(1, str(-1))
    transmission.append(str(-1))
    return transmission

def gen_reversed_transmission():
    transmission = gen_transmission()
    transmission.reverse()
    transmission.append(str(len(transmission)) + " EOT")
    transmission.append(str(-1))
    return transmission

def gen_eot_middle_transmission():
    transmission = gen_transmission()
    index = random.randint(1, len(transmission) - 1)
    transmission[index] = str(index) + " EOT"
    transmission.append(str(-1))
    return transmission