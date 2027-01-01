#include "Scene.h"

void FScene::Initialize(const uint16_t InObjectModelID, const uint16_t InLightModelID)
{
	//Models.emplace_back(MODEL_DIR "Backpack/backpack.obj");

	DefaultObjectModelID = InObjectModelID;
	DefaultLightModelID = InLightModelID;
	ResetToDefaultScene();
}

void FScene::ResetToDefaultScene()
{
	Objects = {
		// Cubes
		{ "Object_", { glm::vec3(-5.0f, 0.0f, -3.0f) }, DefaultObjectModelID },
		{ "Backpack_", { glm::vec3(6.0f, 2.0f, 1.0f) }, DefaultObjectModelID },
		{ "Container_", { glm::vec3(2.0f, 2.0f, -3.0f) }, DefaultObjectModelID }
		//{ { glm::vec3(-4.5f, -4.2f, -2.5f) }, {}, 1.0f, {}, EObjectType::Model }
	};

	Lights = { // Lights
			   { { "Light_",
				   { glm::vec3(-5.0f, 0.0f, 0.0f), {}, {}, glm::vec3(0.3f) },
				   DefaultLightModelID,
				   EObjectType::Light } },
			   { { "Light_",
				   { glm::vec3(6.0f, 2.0f, 4.0f), {}, {}, glm::vec3(0.3f) },
				   DefaultLightModelID,
				   EObjectType::Light } }
	};
}

size_t FScene::AddObject(const glm::vec3& InSpawnPosition)
{
	FObject Object{ "Object_", { InSpawnPosition }, DefaultObjectModelID, EObjectType::Object };
	Objects.emplace_back(std::move(Object));

	return Objects.size() - 1;
}

bool FScene::RemoveObject(const size_t InRemoveIndex)
{
	if (InRemoveIndex >= Objects.size())
	{
		return false;
	}

	Objects.erase(Objects.begin() + InRemoveIndex);
	return true;
}

size_t FScene::AddLight(const glm::vec3& InSpawnPosition)
{
	FLight Light{ "Light_", { InSpawnPosition, {}, {}, glm::vec3(0.3f) }, DefaultLightModelID, EObjectType::Light };
	Lights.emplace_back(std::move(Light));

	return Lights.size() - 1;
}

bool FScene::RemoveLight(const size_t InRemoveIndex)
{
	if (InRemoveIndex >= Lights.size())
	{
		return false;
	}

	Lights.erase(Lights.begin() + InRemoveIndex);
	return true;
}
