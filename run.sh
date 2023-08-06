#!/bin/bash
DIM="${1:-2}"
SIZE="${2:-260}"
rm ./out/*.csv ;
SHELL="bash>>"
echo ${SHELL} $(whoami) is compiling main.cpp
echo ${SHELL} DIM=${DIM} SIZE=${SIZE}
echo ${SHELL} icpx compilation started!
icpx -fsycl -DSYS_DIM=${DIM} -DMESHSIZE=${SIZE} ./mainfile.cpp -o main
if [ $? -eq 0 ]; then
echo ${SHELL} executing mainfile!
./main
fi