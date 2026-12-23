#pragma once

#include <stdexcept>

#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

#include <string>
#include <vector>

#include "Mesh.h"
#include "sgl.h"

class OBJParser
{
public:
	Mesh loadObj(const std::filesystem::path& path);

private:
	Mesh parseObj(std::istream& file);
};