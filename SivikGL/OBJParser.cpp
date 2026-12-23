#include "OBJParser.h"

Mesh OBJParser::loadObj(const std::filesystem::path& path)
{
	std::ifstream file(path);

	if (!file) throw std::runtime_error("Could not open " + path.string());
	return parseObj(file, path.string());
}

Mesh OBJParser::parseObj(std::istream& file, const std::string& fileName)
{
	std::vector<sgl::Vec3> vertices;
	std::vector<int> indices;

	std::string line;

	int vertexCount = 0;
	int faceCount = 0;

	while (std::getline(file, line))
	{
		std::istringstream lineStream(line);
		std::vector<std::string> words;
		std::string word;

		while (lineStream >> word)
		{
			words.push_back(word);
		}

		if (words.size() == 0) continue;

		if (words[0] == "v")
		{
			++vertexCount;
			vertices.push_back(sgl::Vec3{ std::stof(words[1]), std::stof(words[2]), std::stof(words[3]) });
		}
		if (words[0] == "f")
		{
			int first = std::stoi(words[1].substr(0, words[1].find('/'))) - 1;
			int second = std::stoi(words[2].substr(0, words[2].find('/'))) - 1;
			for (int i = 3; i < words.size(); ++i) {
				++faceCount;
				indices.push_back(first);
				indices.push_back(second);
				int third = std::stoi(words[i].substr(0, words[i].find('/'))) - 1;
				indices.push_back(third);
				second = third;
			}
		}
	}

	std::cout << "Successfully loaded " << fileName << " with " << vertexCount << " vertices and " << faceCount << " triangles.\n";

	return Mesh{ vertices, indices };
}