#! /usr/bin/env/ python
import os
from os import *
import string
import time
import re

# Print out the menu
# Save the user's URL in a variable.
#user_url = raw_input ("type the file URL: ")

# Use this variable to save the file on server
#    ... (Need help on this one)

# Convert the file to txt using the converter application
# The converter application "capp" need two parameters that are path1 path2
# It is working like follow"
# capp path1 path2
#I think your approach to use the python's "%" operator is very good. And use
# "os.system" instead "os.popen" is also good.
# I tried something like that and it's working
#    fromURL="usr/local/TestOriginal.ext"
#    toURL="usr/local/ConvertedTest.txt"
#    os.system("capp %s %s" %(fromURL,toURL))

results = file("/root/tmp.snort.results", "w")
results.write("pkt/sec\t%drop\n")
#             start, end, step
for i in range(50, 750, 50):
#for i in range(50, 100, 50):
    print("Starting run with %s packets/sec" %(i))
    os.system("/root/snort_inline_config/snort_inline.sh &> /root/tmp.snort.output &")
    os.system("ssh -C root@131.179.187.107 \"/usr/local/sbin/packit -c %s -b %s -d 131.179.187.109 &>/root/snort.measure.dump &\"" %(i*10, i))
    time.sleep(12)
    
    print("Killing processes.")
    os.system("killall snort_inline")
    os.system("ssh -C root@131.179.187.107 \"pkill -9 packit &>/dev/null &\"")
    time.sleep(2)
    
    os.system("cat /root/tmp.snort.output | grep dropping > /root/tmp.snort.output.2")
    data = file("/root/tmp.snort.output.2", "r")
    txtline = data.readline()
    p = re.compile('[0-9][0-9]*\.[0-9][0-9][0-9]')
    print(txtline)
    m = p.search(txtline)
    if m:
        print '% packets dropped: ', m.group()
    else:
        print 'ERROR: No match'
    data.close()

    results.write("%s\t%s\n" %(i, m.group()))
os.system("cat /root/tmp.snort.output | grep \"Snort rules read...\" > /root/tmp.snort.output.rulecount")
data = file("/root/tmp.snort.output.rulecount", "r")
txtline = data.readline()
print(txtline)
word_list = string.split(txtline)
numrules = string.atoi(word_list[0])
print("Number of rules: %s" %(numrules))
data.close()

results.write("\n%s\tRules processed\n" %(numrules))
results.close()
print("done")


