#include "OBJParser.h"
#include <stdio.h>

Mesh OBJParser::loadObj(const std::filesystem::path& path)
{
	std::ifstream file(path);

	if (!file) throw std::runtime_error("Could not open " + path.string());
	return parseObj(file);
}

Mesh OBJParser::parseObj(std::istream& file)
{
	std::vector<sgl::Vec3> vertices;
	std::vector<int> indices;

	std::string line;

	while (std::getline(file, line))
	{
		std::istringstream lineStream(line);
		std::vector<std::string> words;
		std::string word;

		while (lineStream >> word)
		{
			words.push_back(word);
		}

		if (words[0] == "v")
		{
			vertices.push_back(sgl::Vec3{ std::stof(words[1]), std::stof(words[2]), std::stof(words[3]) });
		}
		if (words[0] == "f")
		{
			for (int i = 1; i < 4; ++i) {
				indices.push_back(std::stoi(words[i].substr(0, words[i].find('/'))) - 1);
				std::cout << words[i] << ", " << words[i].substr(0, words[i].find('/')) << std::endl;
			}
			std::cout << std::endl;
		}
	}

	return Mesh{ vertices, indices };
}