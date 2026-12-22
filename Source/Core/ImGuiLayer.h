#pragma once
#include <cstdint>
#include <string>

class FApplication;
enum class EObjectType : uint8_t;
struct FLight;
struct FRenderSettings;
struct FObject;
using GLFWwindow = struct GLFWwindow;
class FCamera;

// What the transform gizmo does to the selected object
enum class EGizmoOperation : uint8_t
{
	Translate,
	Rotate,
	Scale
};

// Space the gizmo works in: world axes or the object's own axes
enum class EGizmoMode : uint8_t
{
	World,
	Local
};

// Editor / debug UI built on Dear ImGui (GLFW + OpenGL3 backends).
// Lifecycle: Initialize() -> Run() every frame -> Shutdown().
class FImGuiLayer
{
public:
	FImGuiLayer() = default;
	~FImGuiLayer() = default;
	FImGuiLayer(const FImGuiLayer&) = delete;
	FImGuiLayer& operator=(const FImGuiLayer&) = delete;

	// Creates the ImGui context and initializes the backends.
	// Call after the window and the OpenGL context have been created.
	[[nodiscard]] bool Initialize(GLFWwindow* InWindow);

	// Builds and renders one frame of UI.
	// Call once per frame AFTER the scene has been drawn, so the UI ends up on top.
	void Run(FApplication& InApplication, FCamera& InCamera);

	// Shuts the backends down and destroys the context.
	// Call before the window / OpenGL context is destroyed.
	void Shutdown();

private:
	// Top-level "Settings" window; composes all the panels below
	void BuildUi(FApplication& InApplication, FCamera& InCamera);

	// --- Selected object panels ---
	void ImGuiTransformObject(FObject& InObject);
	static void LightEditor(FLight& InLight);

	// --- Scene panels ---
	static void DrawObjects(FApplication& InApplication);
	static void AddObjectOnScene(FApplication& InApplication);
	static void RemoveObjectOnScene(FApplication& InApplication);

	// --- Global settings panels ---
	static void ImGuiRenderSettings(FRenderSettings& InRenderSettings);
	static void ImGuiCamera(FCamera& InCamera);

	// Unique list label, e.g. "Cube_2##2" (text before "##" is shown, the whole string is the ImGui ID)
	static std::string GetObjectLabel(const EObjectType& InObjectType, size_t InIndex);

	inline static int32_t SelectedObject = 0;
	inline static int32_t SelectedLight = 0;

	// Current gizmo settings (the gizmo itself is not enabled yet, see Run())
	EGizmoOperation GizmoOperation = EGizmoOperation::Translate;
	EGizmoMode GizmoMode = EGizmoMode::World;

	bool bInitialized = false;
};
