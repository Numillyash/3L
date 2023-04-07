#!/bin/sh
path=$(pwd)
cd $path/pintos/src/threads
mkdir $path/tests/bear_asshole
make clean
make
clear
echo "\033[0m\033[31m ===================================================== \033[0m\n"
echo "\033[0m\033[31m                     make is done\033[0m\n"
echo "\033[0m\033[31m ===================================================== \033[0m\n"
echo "\033[0m\033[31m                         test1\033[0m\n"
echo "\033[0m\033[31m ===================================================== \033[0m\n"
pintos --qemu --  -q run "bear 5 5" > $path/tests/bear_asshole/test1.txt