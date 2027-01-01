#pragma once
#include <cstdint>
#include <vector>

struct FModelPart
{
	uint16_t MeshID = 0;
	uint16_t MaterialID = 0;
};

struct FRenderModel
{
	std::vector<FModelPart> Parts;
};
