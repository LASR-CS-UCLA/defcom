#!/bin/sh

JAVA=/usr/local/java/bin/java
if [ x$LD_LIBRARY_PATH = x ]; then
    LD_LIBRARY_PATH=/home/vishwa/flapps-jni/stage/i686-pc-linux-gnu/lib:edu/ucla/cs/defcom/stamping_thread
else
  LD_LIBRARY_PATH=/home/vishwa/flapps-jni/stage/i686-pc-linux-gnu/lib:edu/ucla/cs/defcom/stamping_thread:${LD_LIBRARY_PATH}
fi

export JAVA LD_LIBRARY_PATH
