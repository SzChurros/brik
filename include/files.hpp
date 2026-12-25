#ifndef FILES_HPP
#define FILES_HPP
#include <fstream>
#include <vector>
#include <string>

std::vector<std::string> readFile(const char* path);
void writeFile(const char* path, std::vector<std::string> data);

#endif
