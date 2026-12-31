#!/bin/sh

mkdir bin
mkdir build
mkdir build/src

g++ -c -Iinclude src/main.cpp -o build/src/main.cpp.o
g++ -c -Iinclude src/files.cpp -o build/src/files.cpp.o
g++ -c -Iinclude src/gccwrap.cpp -o build/src/gccwrap.cpp.o

g++ build/src/main.cpp.o build/src/files.cpp.o build/src/gccwrap.cpp.o -o bin/brik
