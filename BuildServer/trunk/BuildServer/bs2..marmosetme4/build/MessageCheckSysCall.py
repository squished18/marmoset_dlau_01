#!/usr/bin/env python
import re
from subprocess import Popen, PIPE
from re  import match, search
from sys import exit

#test: public

# Removes C++ style comments from a file and outputs the result to

# the specified output file. Uses a state machine.

def remove_comments(code_file_name, output_file_name):
	current_state = "CODE"
	output_file = open(output_file_name, "w")
	file_text = open(code_file_name).read()
	for file_character in file_text:
		if current_state == "CODE":
			if file_character == "\"":
				current_state = "STRING"
				output_file.write(file_character)
			elif file_character == "/":
				current_state = "COMMENT_POSSIBLE"
			else:
				output_file.write(file_character)
		elif current_state == "COMMENT_POSSIBLE":
			if file_character == "/":
				current_state = "COMMENT_SINGLE_LINE"
			elif file_character == "*":
				current_state = "COMMENT_MULTILINE"
			else:
				current_state = "CODE"
				output_file.write("/")
				output_file.write(file_character)
		elif current_state == "COMMENT_SINGLE_LINE":
			if file_character == "\n":
				current_state = "CODE"
				output_file.write(file_character)
		elif current_state == "COMMENT_MULTILINE":
			if file_character == "*":
				current_state = "COMMENT_MULTILINE_POSSIBLE_END"
		elif current_state == "COMMENT_MULTILINE_POSSIBLE_END":
			if file_character == "/":
				current_state = "CODE"

			else:
				current_state = "COMMENT_MULTILINE"
		elif current_state == "STRING":
			output_file.write(file_character)
			if file_character == "\"":
				current_state = "CODE"


remove_comments("Message.cpp","Message_no_comment.cpp")
f = open("Message_no_comment.cpp", "r")

sys_func = re.compile('(system\w*\(\w*\))')

sys_call = 0


for index, line in enumerate(f):
	if sys_func.search(line):
		sys_call = 1

if sys_call:
	print ("system call found")
	exit(-1)

print ("passed")
exit(0)
