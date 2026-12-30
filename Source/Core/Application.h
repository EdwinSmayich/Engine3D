#pragma once
// GLAD must be included BEFORE GLFW - it provides the OpenGL headers.
#include "GlfwContext.h"
#include "Window.h"
#include "Scene.h"
#include "Renderer/Renderer.h"
#include "ImGuiLayer.h"
#include "Light.h"
#include "Input/Input.h"

struct FRenderSettings
{
	float BackgroundColor[3] = { 0.1f, 0.1f, 0.1f };
	float AmbientStrength = 0.15f;
	bool bWireframe = false;
};

struct FRenderView
{
	std::vector<FLight> Lights;

	glm::mat4 Projection = { 1.0f };
	glm::mat4 View = { 1.0f };
	glm::vec3 ViewPosition = { 0.0f, 0.0f, 0.0f };
	FRenderSettings RenderSettings;
	int32_t WidthScreen = 0;
	int32_t HeightScreen = 0;
};

class FApplication
{
public:
	FApplication() = default;
	~FApplication() = default;

	FApplication(const FApplication&) = delete;
	FApplication& operator=(const FApplication&) = delete;

	FApplication(FApplication&&) = delete;
	FApplication& operator=(FApplication&&) = delete;

	[[nodiscard]] bool Initialize(const std::string& InWindowName, int32_t InWidth, int32_t InHeight);
	void Run();
	void Shutdown();

	FRenderSettings& GetRenderSettings()
	{
		return RenderSettings;
	}

private:
	inline void InputUpdate(float InDeltaTime);
	inline FRenderView BuildRenderView();

	FGlfwLibrary GlfwContext;
	FWindow Window;
	FInput Input;
	FScene Scene;
	FRenderer Renderer;
	FImGuiLayer ImGuiLayer;

	FRenderSettings RenderSettings;

	bool bCursorModeActive = false; // false means that the mouse is hidden (we're controlling the camera)
};
