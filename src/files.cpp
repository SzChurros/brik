#include <files.hpp>

std::vector<std::string> readFile(const char* path)
{
	std::string crnt = "";
	std::vector<std::string> ret = {};
	std::fstream file(path);

	if (!file.is_open())
		return {"err:nofile"};

	while (getline(file, crnt))
		ret.push_back(crnt);

	file.close();
	return ret;
}

void writeFile(const char* path, std::vector<std::string> data)
{
	std::string dat = "";

	for (int i = 0; i < data.size(); i++)
		dat += data[i];

	std::ofstream file(path);
	
	file << dat;

	file.close();
	return;
}
