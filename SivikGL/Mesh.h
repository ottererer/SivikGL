#pragma once
#include <vector>
#include "sgl.h"

struct Mesh {
	std::vector<sgl::Vec3> vertices;
	std::vector<int> indices;
};
