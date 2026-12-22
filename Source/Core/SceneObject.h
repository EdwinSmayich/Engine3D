#pragma once
#include "Math/Transform.h"

// Base object
enum class EObjectType : uint8_t
{
	Light,
	Cube,
	Model
};

struct FObject
{
	FTransform Transform;
	float BoundingRadius = 0.4f;
	EObjectType ObjectType = EObjectType::Cube;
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
	FTransform Transform;
	//glm::vec3 Direction = { 0.0f, 0.0f, -1.0f };
	glm::vec3 Color = { 1.0f, 1.0f, 1.0f };

	// Attenuation
	float Constant = 1.0f;
	float Linear = 0.045f;
	float Quadratic = 0.0075f;

	// Spotlight cone (stored as cosines)
	float InnerCutoff = glm::cos(glm::radians(12.0f));
	float OuterCutoff = glm::cos(glm::radians(18.0f));

	EObjectType Type = EObjectType::Light;
	ELightType LightingType = ELightType::Point;
};
