#!/bin/sh

. ./envset.sh
${JAVA} -classpath .:FLAPPS.jar:${CLASSPATH} -jar DefCOM_FLAPPS.jar $*
