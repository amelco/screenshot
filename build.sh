#!/bin/bash

set -xe

gcc -o scr -g -I./include main.c -L./lib -l:libraylib.a -lm