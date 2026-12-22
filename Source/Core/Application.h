#pragma once
// GLAD must be included BEFORE GLFW - it provides the OpenGL headers.
#include "GlfwContext.h"
#include "Window.h"
#include "AppContext.h"
#include "Renderer/Renderer.h"
#include "ImGuiLayer.h"
#include "Light.h"
#include "Input/Input.h"
#include "SceneObject.h"

struct FRenderSettings
{
	float BackgroundColor[3] = { 0.1f, 0.1f, 0.1f };
	float AmbientStrength = 0.15f;
	bool bWireframe = false;
};

struct FRenderView
{
	std::vector<FObject> Objects;
	std::vector<FLight> Lights;
	int32_t SelectedObject = 0;
	int32_t SelectedLight = 0;

	glm::mat4 Projection = { 1.0f };
	glm::mat4 View = { 1.0f };
	glm::vec3 ViewPosition = { 0.0f, 0.0f, 0.0f };
	glm::vec3 ViewFrontVector = { 0.0f, 0.0f, -1.0f };
	FRenderSettings RenderSettings;
};

class FApplication
{
public:
	FApplication() = default;
	~FApplication();

	FApplication(const FApplication&) = delete;
	FApplication& operator=(const FApplication&) = delete;

	FApplication(FApplication&&) = delete;
	FApplication& operator=(FApplication&&) = delete;

	[[nodiscard]] bool Initialize(const std::string& InWindowName, int32_t InWidth, int32_t InHeight);
	void Run();
	void Shutdown();

private:
	inline void InputUpdate(float InDeltaTime);
	inline FRenderView& BuildRenderView();
	static inline FLight MakeRenderLight(const FLight& InLight);

	FRenderView RenderView;

	FGlfwLibrary GlfwContext;
	FWindow Window;
	FInput Input;
	FAppContext Context;
	FRenderer Renderer;
	FImGuiLayer ImGuiLayer;
};
