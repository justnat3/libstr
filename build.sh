#!/bin/bash 
clang -fsanitize=undefined -Wall -Wpedantic -g -o main main.c; ./main
