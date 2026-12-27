#pragma once
#include <cstdint>
#include <string>
#include <vector>

enum class EObjectType : uint8_t;
struct FScene;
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

enum class EImGuiObjectType : uint8_t
{
	None = 0,
	Light,
	Cube,
	Object,
	Model,

	Count
};

struct FSelectionType
{
	std::string Prefix = "Object_";
	uint32_t Index = 0;
	EImGuiObjectType Type = EImGuiObjectType::None;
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
	[[nodiscard]] bool Initialize(GLFWwindow* InWindow, const FScene& InScene);

	// Builds and renders one frame of UI.
	// Call once per frame AFTER the scene has been drawn, so the UI ends up on top.
	void Run(FScene& InScene, FRenderSettings& InRenderSettings);

	// Shuts the backends down and destroys the context.
	// Call before the window / OpenGL context is destroyed.
	void Shutdown();

private:
	// Top-level "Settings" window; composes all the panels below
	void BuildUi(FScene& InScene, FRenderSettings& InRenderSettings);

	// --- Selected object panels ---
	void ImGuiTransformObject(FObject& InObject);
	void LightEditor(FLight& InLight);

	// --- Scene panels ---
	void DrawObjects();
	void AddObjectOnScene(FScene& InScene);
	void RemoveObjectOnScene(FScene& InScene);

	// --- Global settings panels ---
	void ImGuiRenderSettings(FRenderSettings& InRenderSettings);
	void ImGuiCamera(FCamera& InCamera);

	// Unique list label, e.g. "Cube_2##2" (text before "##" is shown, the whole string is the ImGui ID)
	FSelectionType CreateSelectedObject(const EObjectType& InObjectType, size_t InIndex) const;
	std::string MakeObjectPrefix(EImGuiObjectType InType, uint32_t InIndex) const;

	std::vector<FSelectionType> Selections;

	int32_t SelectedObject = 0;
	uint32_t NextCubeId = 0;
	uint32_t NextLightId = 0;
	uint32_t NextModelId = 0;
	//inline static int32_t SelectedLight = 0;

	// Current gizmo settings (the gizmo itself is not enabled yet, see Run())
	EGizmoOperation GizmoOperation = EGizmoOperation::Translate;
	EGizmoMode GizmoMode = EGizmoMode::World;

	//bool bDraggingObject = false; // Status: "I'm dragging it right now"

	bool bInitialized = false;
};
