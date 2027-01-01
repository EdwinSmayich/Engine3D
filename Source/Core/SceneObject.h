#pragma once
#include "Math/Transform.h"
#include <string>

// Base object
enum class EObjectType : uint8_t
{
	Light,
	Object,
};

struct FObject
{
	std::string Prefix = "Object_";
	FTransform Transform;
	uint16_t ModelID = UINT16_MAX;
	EObjectType ObjectType = EObjectType::Object;
	float BoundingRadius = 0.4f;
};

// Lighting
enum class ELightType : uint8_t
{
	Directional = 0,
	Point = 1,
	Spot = 2,
};

struct FLight
{
	FObject Object{ "Light_", {}, UINT16_MAX, EObjectType::Light };

	glm::vec3 Color = { 1.0f, 1.0f, 1.0f };

	// Attenuation
	float Constant = 1.0f;
	float Linear = 0.045f;
	float Quadratic = 0.0075f;

	// Spotlight cone (stored as cosines)
	float InnerCutoff = glm::cos(glm::radians(12.0f));
	float OuterCutoff = glm::cos(glm::radians(18.0f));

	ELightType LightingType = ELightType::Point;
};
