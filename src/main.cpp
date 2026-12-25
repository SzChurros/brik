#include <stdio.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <cstring>

#include <files.hpp>

#define verMajor 2
#define verMinor 0
#define verHotfix 0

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

    std::string gcc = "gcc";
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

	if (filecontent[crntln++] == "c")
		compileonly = 1;
	else if (filecontent[crntln++] == "b")
		system("mkdir bin");
    else
        return 0;

    while (filecontent[crntln][0] == ';')
            crntln++;
	projectname = filecontent[crntln++];

    while (filecontent[crntln][0] == ';')
            crntln++;
	nLeft = stoi(filecontent[crntln++]);
    
	for (int i = 0; i < nLeft; i++) {
		command = "mkdir build/" + filecontent[crntln++];

		system(command.c_str());
	}

	printf("remade folder structure\n");

	while(filecontent[crntln] != "eof") {
        if (filecontent[crntln][0] == ';') {
            crntln++;
            continue;
        }
		if (filecontent[crntln] == "cpp") {
			crntln++;
			cpp = 1;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++) {
				std::string fileName = filecontent[crntln++];
				command = gpp + " -c " + fileName + " -o build/" + fileName + ".o";
				system(command.c_str());
				tolink.push_back("build/" + fileName + ".o");
				printf("compiled %s using g++\n", fileName.c_str());
			}
		}
		else if (filecontent[crntln] == "c") {
			crntln++;
			nLeft = stoi(filecontent[crntln++]);
			for (int i = 0; i < nLeft; i++) {
				std::string fileName = filecontent[crntln++];
				command = gcc + " -c " + fileName + " -o build/" + fileName + ".o";
				system(command.c_str());
				tolink.push_back("build/" + fileName + ".o");
				printf("compiled %s using gcc\n", fileName.c_str());
			}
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
			gcc = filecontent[crntln++];
		}
        else if (filecontent[crntln] == "gpp") {
			crntln++;
			gpp = filecontent[crntln++];
		}
	}

	if (!compileonly) {
		if (cpp)
			command = "g++ ";
		else
			command = "gcc ";

        for (int i = 0; i < flags.size(); i++) {
			command += flags[i] + " ";
			printf("added flag: %s\n", flags[i].c_str());
		}

        for (int i = 0; i < includeDirs.size(); i++) {
			command += "-I" + includeDirs[i] + " ";
			printf("added include dir: %s\n", includeDirs[i].c_str());
		}

		for (int i = 0; i < tolink.size(); i++) {
			command += tolink[i] + " ";
			printf("added: %s\n", tolink[i].c_str());
		}

		command += "-o bin/" + projectname;

		system(command.c_str());
		printf("built executable\n");
	}

	printf("\ndone!\n");

	return 0;
}
