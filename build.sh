#!/bin/sh

mkdir bin
mkdir build
mkdir build/src

g++ -c src/main.cpp -o build/src/main.cpp.o

g++ build/src/main.cpp.o -o bin/brik
