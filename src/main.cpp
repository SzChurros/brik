#include <stdio.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <cstring>

#include <files.hpp>
#include <gccwrap.hpp>

#define verMajor 2
#define verMinor 1
#define verHotfix 1

int main (int argc, char* argv[])
{
	if (argc != 2) {
		return -1;
	}

	if (strcmp(argv[1], "-h") == 0) {
		printf("brik by SzChurros v%i.%i.%i\n", verMajor, verMinor, verHotfix);
		return 0;
	}

	std::vector<std::string> filecontent = readFile(argv[1]);
	if (filecontent[0] == "err:nofile") {	
		printf("file does not exist mate\n");
		return 1;
	}

	system("mkdir build");

    std::string gccc = "gcc";
    std::string gpp = "g++";
	
	int crntln = 0;
	int nLeft = 0;

	bool compileonly = 0;
	bool cpp = 0;
    
    std::vector<std::string> includeDirs = {};
	std::vector<std::string> tolink = {};
	std::vector<std::string> flags = {};

	std::string projectname = "";
	std::string command = "";

	printf("set up brik's variables\n");

	if (filecontent[crntln] == "c")
		compileonly = 1;
	else if (filecontent[crntln] == "b")
		system("mkdir bin");
    else
        return 0;

    crntln++;

    while (filecontent[crntln][0] == ';')
            crntln++;
	projectname = filecontent[crntln++];

    while (filecontent[crntln][0] == ';')
            crntln++;
	nLeft = stoi(filecontent[crntln++]);
    
	for (int i = 0; i < nLeft; i++) {
		command = "mkdir build/" + filecontent[crntln];
		system(command.c_str());
        printf("did %s\n", command.c_str());
        crntln++;
	}

	printf("remade folder structure\n");

	while(filecontent[crntln] != "eof" && crntln < filecontent.size()) {
        if (filecontent[crntln][0] == ';') {
            crntln++;
            continue;
        }
		if (filecontent[crntln] == "cpp") {
			crntln++;
			cpp = 1;
			nLeft = stoi(filecontent[crntln++]);
            printf("%i C++ files to compile\n", nLeft);
			for (int i = 0; i < nLeft; i++) {
                printf("[%i/%i] ", i+1, nLeft);
                printf("%s\n", filecontent[crntln].c_str());
				std::string fileName = filecontent[crntln++];
        std::vector<std::string> inputFileName = {"-c", fileName};
        std::string outFileName = "build/" + fileName + ".o";
				if (gcc(gpp.c_str(), &flags, &includeDirs, &inputFileName, outFileName.c_str()) == 0) {
                    tolink.push_back(outFileName);
                }
			}
            nLeft = 0;
            printf("C++ files compiled\n");
		}
		else if (filecontent[crntln] == "c") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
            printf("%i C files to compile\n", nLeft);
			for (int i = 0; i < nLeft; i++) {
                printf("[%i/%i] ", i+1, nLeft);
                printf("%s\n", filecontent[crntln].c_str());
				std::string fileName = filecontent[crntln++];
        std::vector<std::string> inputFileName = {"-c", fileName};
        std::string outFileName = "build/" + fileName + ".o";
				if (gcc(gccc.c_str(), &flags, &includeDirs, &inputFileName, outFileName.c_str()) == 0) {
                    tolink.push_back(outFileName);
                }
			}
            nLeft = 0;
            printf("C files compiled\n");
		}
		else if (filecontent[crntln] == "flag") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++)
				flags.push_back(filecontent[crntln++]);
		}
        else if (filecontent[crntln] == "cp") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++) {
				std::string cpFile = filecontent[crntln++];
			    command = "cp " + cpFile + " bin/" + cpFile;
			    system(command.c_str());
			    printf("copied: %s", cpFile.c_str());
            }
		}
    else if (filecontent[crntln] == "cpd") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++) {
				std::string cpDir = filecontent[crntln++];
			    command = "cp -r " + cpDir + " bin/" + cpDir;
			    system(command.c_str());
			    printf("copied: %s", cpDir.c_str());
            }
		}
    else if (filecontent[crntln] == "incl") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++)
				includeDirs.push_back(filecontent[crntln++]);
		}
    else if (filecontent[crntln] == "gcc") {
			crntln++;
			gccc = filecontent[crntln++];
		}
    else if (filecontent[crntln] == "gpp") {
			crntln++;
			gpp = filecontent[crntln++];
		}
    else if (filecontent[crntln] == "clrflag") {
      crntln++;
      flags = {};
    }
    else if (filecontent[crntln] == "clrincl") {
      crntln++;
      includeDirs = {};
    }
	}

	if (!compileonly) {
    std::string outputBinaryFile = "bin/" + projectname;
    if (cpp) {
      if (gcc(gpp.c_str(), &flags, &includeDirs, &tolink, outputBinaryFile.c_str())) {
        printf("linking failed 2");
        return 2;
      }
    }
    else {
      if (gcc(gccc.c_str(), &flags, &includeDirs, &tolink, outputBinaryFile.c_str())) {
        return 3;
        printf("linking failed 3");
      }
    }
	}

	printf("\ndone!\n");

	return 0;
}
