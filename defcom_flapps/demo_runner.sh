#!/bin/sh

. ./envset.sh
${JAVA} -classpath .:/home/vishwa/flapps-jni/stage/i686-pc-linux-gnu/share/FLAPPS.jar:${CLASSPATH} -jar DefCOM_FLAPPS.jar $*
