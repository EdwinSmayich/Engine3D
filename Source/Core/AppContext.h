#pragma once
#include "Materials.h"
#include "Scene/Camera/Camera.h"

struct FAppContext
{
	/*void Initialize();
	void Shutdown();*/

	FMaterialLibrary Materials;

	glm::mat4 Projection = { 1.0f };
	glm::mat4 View = { 1.0f };
	FCamera MainCamera;

	bool bCursorModeActive = false; // false means that the mouse is hidden (we're controlling the camera)
	bool bDraggingObject = false;   // Status: "I'm dragging it right now"
};
