#include "Scene.h"

void FScene::Initialize()
{
	//Models.emplace_back(MODEL_DIR "Backpack/backpack.obj");
	ResetToDefaultScene();
}

void FScene::ResetToDefaultScene()
{
	Objects = {
		// Cubes
		{ "Object_", { glm::vec3(-5.0f, 0.0f, -3.0f) } },
		{ "Backpack_", { glm::vec3(6.0f, 2.0f, 1.0f) } },
		{ "Container_", { glm::vec3(2.0f, 2.0f, -3.0f) } }
		//{ { glm::vec3(-4.5f, -4.2f, -2.5f) }, {}, 1.0f, {}, EObjectType::Model }
	};

	Lights = { // Lights
			   { { "Light_", { glm::vec3(-5.0f, 0.0f, 0.0f) }, EObjectType::Light } },
			   { { "Light_", { glm::vec3(6.0f, 2.0f, 4.0f) }, EObjectType::Light } }
	};
}
