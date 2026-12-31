#ifndef GCCWRAP_HPP
#define GCCWRAP_HPP

#include <stdio.h>
#include <vector>
#include <string>

int gcc(const char* binary, std::vector<std::string>* flags, std::vector<std::string>* inDirs, std::vector<std::string>* input, const char* output);

#endif
