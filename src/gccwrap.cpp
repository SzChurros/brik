#include <gccwrap.hpp>

#include <stdio.h>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>

int gcc(const char* binary, std::vector<std::string>* flags, std::vector<std::string>* inDirs, std::vector<std::string>* input, const char* output) {
  if (std::strcmp(binary,"") == 0) {
    printf("gccwrap error: \"binary\" is empty");
    return -1;
  }
  if (std::strcmp(binary,"") == 0) {
    printf("gccwrap error: \"output\" is empty");
    return -2;
  }

  std::string command = "";
  command += binary;
  command += " ";
  
  if (flags != nullptr)
    for (int i = 0; i < flags->size(); i++) {
		  command += (*flags)[i] + " ";
		  printf("added flag: %s\n", (*flags)[i].c_str());
	  }
  
  if (inDirs != nullptr)
    for (int i = 0; i < inDirs->size(); i++) {
		  command += "-I" + (*inDirs)[i] + " ";
		  printf("added include dir: %s\n", (*inDirs)[i].c_str());
	  }

  if (input != nullptr) {
    if (input->size() == 0) {
      printf("gccwrap error: input is empty"); 
      return 2;
    }
	  for (int i = 0; i < input->size(); i++) {
  	  command += (*input)[i] + " ";
		  printf("added: %s\n", (*input)[i].c_str());
	  }
  }
  else {
    printf("gccwrap error: input nonexistent");
    return 1;
  }

	command += "-o ";
  command += output;

	system(command.c_str());
	printf("done gcc/g++ task\n");

  return 0;
}
