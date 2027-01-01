#pragma once
#include <vector>
#include "SceneObject.h"
#include "Scene/Camera/Camera.h"

struct FScene
{
	void Initialize(uint16_t InObjectModelID, uint16_t InLightModelID);
	void ResetToDefaultScene();

	[[nodiscard]] size_t AddObject(const glm::vec3& InSpawnPosition);
	bool RemoveObject(size_t InRemoveIndex);

	[[nodiscard]] size_t AddLight(const glm::vec3& InSpawnPosition);
	bool RemoveLight(size_t InRemoveIndex);

	std::vector<FObject> Objects;
	std::vector<FLight> Lights;

	FCamera MainCamera;

	uint16_t DefaultObjectModelID = UINT16_MAX;
	uint16_t DefaultLightModelID = UINT16_MAX;
};
