#pragma once
#include <vector>
#include "SceneObject.h"
#include "Scene/Camera/Camera.h"

struct FScene
{
	void Initialize();
	void ResetToDefaultScene();

	std::vector<FObject> Objects;
	std::vector<FLight> Lights;

	FCamera MainCamera;
};
