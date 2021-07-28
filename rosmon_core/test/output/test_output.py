#!/usr/bin/env python

import unittest
import subprocess
import time

class OutputTest(unittest.TestCase):
	def test_correct_output(self):
		process = subprocess.Popen(["rosrun", "rosmon_core", "rosmon", "--disable-ui", "rosmon_core", "printer.launch"], stdout=subprocess.PIPE)
		time.sleep(1.0)
		process.terminate()
		(stdoutdata, stderrdata) = process.communicate()
		lines = stdoutdata.split('\n')
		found = False
		for line in lines:
			pos = line.find("test_string_printed")
			if pos != -1:
				found = True
				program_output = line[pos:]
				print(program_output)
				self.assertEqual(program_output, "test_string_printed")
		self.assertTrue(found)

if __name__ == '__main__':
	import rostest
	rostest.rosrun('rosmon_core', 'output', OutputTest)
