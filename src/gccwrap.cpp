#include <gccwrap.hpp>

#include <stdio.h>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>

int gcc(const char* binary, std::vector<std::string>* flags, std::vector<std::string>* inDirs, std::vector<std::string>* input, const char* output) {
  printf("initialising  %s task %s\n", binary, output);

  if (std::strcmp(binary,"") == 0) {
    printf("gccwrap error: \"binary\" is empty");
    return -1;
  }
  if (std::strcmp(output,"") == 0) {
    printf("gccwrap error: \"output\" is empty");
    return -2;
  }

  std::string command = "";
  command += binary;
  command += " ";
  
  if (flags != nullptr)
    for (int i = 0; i < flags->size(); i++) {
		  command += "\"" + (*flags)[i] + "\" ";
		  printf("added flag: %s\n", (*flags)[i].c_str());
	  }
  
  if (inDirs != nullptr)
    for (int i = 0; i < inDirs->size(); i++) {
		  command += "\"-I" + (*inDirs)[i] + "\" ";
		  printf("added include dir: %s\n", (*inDirs)[i].c_str());
	  }

  if (input != nullptr) {
    if (input->size() == 0) {
      printf("gccwrap error: input is empty"); 
      return 2;
    }
	  for (int i = 0; i < input->size(); i++) {
  	  command += "\"" + (*input)[i] + "\" ";
		  printf("added: %s\n", (*input)[i].c_str());
	  }
  }
  else {
    printf("gccwrap error: input nonexistent");
    return 1;
  }

	command += "-o \"";
    command += output;
    command += "\"";

	int result = system(command.c_str());
    
    if (result != 0) {
        printf("%s task %s failed with error code: %i\n", binary, output, result);
        return 3;
    }
    else
	    printf("done %s task %s\n", binary, output);

  return 0;
}
