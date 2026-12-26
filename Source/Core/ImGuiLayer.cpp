#include "ImGuiLayer.h"

#include "Application.h"
#include "SceneObject.h"
#include "Core/Scene.h"

#include <imgui.h>
#include <ImGuizmo.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

bool FImGuiLayer::Initialize(GLFWwindow* InWindow, FScene& InScene)
{
	if (InWindow == nullptr)
	{
		return false;
	}

	// Checks that the headers match the compiled ImGui library (struct sizes, etc.)
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();

	// `true` = the backend installs its own GLFW callbacks (mouse, keyboard, scroll, chars),
	// chaining any callbacks that were already set
	if (!ImGui_ImplGlfw_InitForOpenGL(InWindow, true))
	{
		ImGui::DestroyContext();
		return false;
	}

	if (!ImGui_ImplOpenGL3_Init("#version 460"))
	{
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
		return false;
	}

	for (size_t Index = 0; Index < InScene.Objects.size(); ++Index)
	{
		EObjectType ObjectType = InScene.Objects[Index].ObjectType;
		Selections.emplace_back(GetObjectLabel(ObjectType, Index));
	}

	for (size_t Index = 0; Index < InScene.Lights.size(); ++Index)
	{
		EObjectType LightType = InScene.Lights[Index].Type;
		Selections.emplace_back(GetObjectLabel(LightType, Index));
	}

	bInitialized = true;
	return true;
}

void FImGuiLayer::Run(FScene& InScene, FRenderSettings& InRenderSettings)
{
	// 1. Start of a new frame
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	ImGuizmo::BeginFrame();

	// 2. Building the UI
	BuildUi(InScene, InRenderSettings);

	// 3. Frame completion and rendering in OpenGL
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	// NOTE (gizmo, currently disabled): at this position the block below runs AFTER ImGui::Render(),
	// so it can no longer affect the frame. ImGuizmo::Manipulate() has to be called between
	// BeginFrame() and Render(), and it needs the View/Projection matrices (Run() doesn't receive them yet).
	// After a rotation, RotationEuler must also be refreshed from the quaternion,
	// otherwise the "Rotate" field in the UI goes out of sync with the real rotation.
	/*if (!Ctx->SceneObjects.empty())
	{
		FTransform& TransformObj = Ctx->SceneObjects[Ctx->SelectedObject].Transform;

		const ImGuiIO& Io = ImGui::GetIO();
		ImGuizmo::SetOrthographic(false);
		ImGuizmo::SetRect(0.0f, 0.0f, Io.DisplaySize.x, Io.DisplaySize.y);

		ImGuizmo::OPERATION Operation = ImGuizmo::TRANSLATE;
		if (Ctx->GizmoOperation == EGizmoOperation::Rotate)
		{
			Operation = ImGuizmo::ROTATE;
		}
		else if (Ctx->GizmoOperation == EGizmoOperation::Scale)
		{
			Operation = ImGuizmo::SCALE;
		}

		const ImGuizmo::MODE Mode = (Ctx->GizmoMode == EGizmoMode::Local) ? ImGuizmo::LOCAL : ImGuizmo::WORLD;

		glm::mat4 GizmoModel = TransformObj.GetMatrix();
		ImGuizmo::Manipulate(
			glm::value_ptr(View), glm::value_ptr(Projection), Operation, Mode, glm::value_ptr(GizmoModel));

		if (ImGuizmo::IsUsing())
		{
			glm::vec3 NewScale;
			glm::quat NewRot;
			glm::vec3 NewPos;
			glm::vec3 Skew;
			glm::vec4 Perspective;
			glm::decompose(GizmoModel, NewScale, NewRot, NewPos, Skew, Perspective);

			TransformObj.Position = NewPos;
			TransformObj.Rotation = NewRot;
			TransformObj.Scale = NewScale;
		}
	}*/
}

void FImGuiLayer::Shutdown()
{
	if (!bInitialized)
	{
		return; // Initialize() if there was an error, I deleted everything myself
	}

	// Reverse order of initialization: renderer backend -> platform backend -> context
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	bInitialized = false;
}

void FImGuiLayer::BuildUi(FScene& InScene, FRenderSettings& InRenderSettings)
{
	ImGui::Begin("Settings");
	ImGui::Text("FPS %.1f", static_cast<double>(ImGui::GetIO().Framerate));

	// Scrollable content area. A negative height means "fill the window, but leave 25 px free at the bottom"
	// Note: EndChild() must be called even if BeginChild() returned false
	if (ImGui::BeginChild("Settings Content", ImVec2(0.0f, -25.0f)))
	{
		ImGuiRenderSettings(InRenderSettings);

		ImGui::Separator();
		ImGuiCamera(InScene.MainCamera);

		ImGui::Separator();
		AddObjectOnScene(InScene);
		RemoveObjectOnScene(InScene);
		DrawObjects(InScene);

		// Object editors are shown only for a valid selection.
		// The reference is taken AFTER add/remove above, so it can't be invalidated by the vector changing
		if (SelectedObject >= 0 && SelectedObject < static_cast<int32_t>(Selections.size()))
		{
			const uint32_t Index = Selections[SelectedObject].Index;
			const EImGuiObjectType Type = Selections[SelectedObject].Type;
			
			if (Type == EImGuiObjectType::Light)
			{
				FLight& Light = InScene.Lights[Index];
				LightEditor(Light);
			}
			else
			{
				FObject& Object = InScene.Objects[Index];
				ImGui::Separator();
				ImGuiTransformObject(Object);
			}
		}
	}
	ImGui::EndChild();

	ImGui::End();
}

void FImGuiLayer::ImGuiTransformObject(FObject& InObject)
{
	// Gizmo operation (Move / Rotate / Scale)
	ImGui::Text("Gizmo:");
	if (ImGui::RadioButton("Move", GizmoOperation == EGizmoOperation::Translate))
	{
		GizmoOperation = EGizmoOperation::Translate;
	}
	ImGui::SameLine();
	if (ImGui::RadioButton("Rotate", GizmoOperation == EGizmoOperation::Rotate))
	{
		GizmoOperation = EGizmoOperation::Rotate;
	}
	ImGui::SameLine();
	if (ImGui::RadioButton("Scale", GizmoOperation == EGizmoOperation::Scale))
	{
		GizmoOperation = EGizmoOperation::Scale;
	}

	// Gizmo space (World / Local)
	if (ImGui::RadioButton("World", GizmoMode == EGizmoMode::World))
	{
		GizmoMode = EGizmoMode::World;
	}
	ImGui::SameLine();
	if (ImGui::RadioButton("Local", GizmoMode == EGizmoMode::Local))
	{
		GizmoMode = EGizmoMode::Local;
	}

	ImGui::Separator();
	glm::vec3 ObjPos = InObject.Transform.Position;
	if (ImGui::DragFloat3("Position", &ObjPos.x, 0.1f))
	{
		InObject.Transform.Position = ObjPos;
	}

	// Read-only view of the actual rotation; it is edited through the Euler angles below
	const glm::quat ObjQuatRot = InObject.Transform.Rotation;
	ImGui::Text(
		"Quat:  W:%.3f  X:%.3f  Y:%.3f  Z:%.3f",
		static_cast<double>(ObjQuatRot.w),
		static_cast<double>(ObjQuatRot.x),
		static_cast<double>(ObjQuatRot.y),
		static_cast<double>(ObjQuatRot.z));

	// Euler angles in degrees; the quaternion is rebuilt from them only when the user changes the value
	glm::vec3 ObjEulerRot = InObject.Transform.RotationEuler;
	if (ImGui::DragFloat3("Rotate", &ObjEulerRot.x, 1.0f))
	{
		InObject.Transform.RotationEuler = ObjEulerRot;
		InObject.Transform.UpdateRotationFromEuler();
	}

	// Scale is clamped to [0.05, 20] to avoid degenerate (zero / negative) scale
	glm::vec3 ObjScale = InObject.Transform.Scale;
	if (ImGui::DragFloat3("Scale", &ObjScale.x, 0.05f, 0.05f, 20.0f))
	{
		InObject.Transform.Scale = ObjScale;
	}
}

void FImGuiLayer::LightEditor(FLight& InLight)
{
	// Light settings (shown only for light objects)
	ImGui::Separator();

	ImGui::ColorEdit3("Light Color", &InLight.Color.x);
	//ImGui::Checkbox("Animate Light", &InSceneObjects.LightData.bAnimateLight);

	// Type of Lighting
	// The order must match the ELightType enum: the combo index is cast directly to it
	constexpr std::array<const char*, 3> LightTypeNames = { "Direction", "Point", "Spot" };

	assert(static_cast<uint8_t>(InLight.LightingType) < LightTypeNames.size() && "Invalid ELightType");

	int32_t CurrentType = static_cast<int>(InLight.LightingType);
	if (ImGui::Combo("Type", &CurrentType, LightTypeNames.data(), LightTypeNames.size()))
	{
		InLight.LightingType = static_cast<ELightType>(CurrentType);
	}

	// Show only the parameters relevant for the selected light type
	switch (InLight.LightingType)
	{
		case ELightType::Directional:
		{
			ImGui::SliderFloat3("Direction", &InLight.Transform.RotationEuler.x, -1.0f, 1.0f);
			break;
		}
		case ELightType::Point:
		{
			// Attenuation coefficients: 1 / (constant + Linear * d + Quadratic * d^2)
			ImGui::DragFloat("Linear", &InLight.Linear, 0.001f, 0.0f, 1.0f);
			ImGui::DragFloat("Quadratic", &InLight.Quadratic, 0.0001f, 0.0f, 1.0f);
			break;
		}
		case ELightType::Spot:
		{
			// Cutoffs are stored as cosines of the angle (cheap to compare in the shader),
			// but are edited in degrees here
			float InnerAngle = glm::degrees(glm::acos(glm::clamp(InLight.InnerCutoff, -1.0f, 1.0f)));
			float OuterAngle = glm::degrees(glm::acos(glm::clamp(InLight.OuterCutoff, -1.0f, 1.0f)));

			// TODO: There might be a problem in the future
			ImGui::DragFloat3("Direction", &InLight.Transform.RotationEuler.x, 0.01f, -1.0f, 1.0f);

			// Inner cone must never be wider than the outer one, so each slider is limited by the other
			if (ImGui::SliderFloat("Inner Cutoff", &InnerAngle, 0.0f, 90.0f))
			{
				InLight.InnerCutoff = glm::cos(glm::radians(glm::min(InnerAngle, OuterAngle)));
			}
			if (ImGui::SliderFloat("Outer Cutoff", &OuterAngle, 0.0f, 90.0f))
			{
				InLight.OuterCutoff = glm::cos(glm::radians(glm::max(OuterAngle, InnerAngle)));
			}
			break;
		}
	}
}

void FImGuiLayer::DrawObjects(const FScene& InScene)
{
	if (ImGui::CollapsingHeader("Scene Objects", ImGuiTreeNodeFlags_DefaultOpen))
	{
		// Fixed-height bordered box; scrolls when there are many objects
		if (ImGui::BeginChild("Objects", ImVec2(0.0f, 100.0f), ImGuiChildFlags_Borders))
		{
			// 3-column grid, each cell is one selectable object
			if (ImGui::BeginTable("SortTable", 3, ImGuiTableFlags_BordersInnerH))
			{
				for (size_t Index = 0; Index < Selections.size(); ++Index)
				{
					if (Selections[Index].Type == EImGuiObjectType::Light)
					{
						ImGui::TableNextColumn();

						const bool bIsSelected = (SelectedObject == static_cast<int32_t>(Index));
						const std::string Label = Selections[Index].Prefix;

						// Clicking an item makes it the selected object
						if (ImGui::Selectable(Label.c_str(), bIsSelected, 0, ImVec2(80.0f, 0.0f)))
						{
							SelectedObject = static_cast<int32_t>(Index);
						}
					}
					if (Selections[Index].Type == EImGuiObjectType::Cube)
					{
						ImGui::TableNextColumn();

						const bool bIsSelected = (SelectedObject == static_cast<int32_t>(Index));
						const std::string Label = Selections[Index].Prefix;

						// Clicking an item makes it the selected object
						if (ImGui::Selectable(Label.c_str(), bIsSelected, 0, ImVec2(80.0f, 0.0f)))
						{
							SelectedObject = static_cast<int32_t>(Index);
						}
					}
				}
				/*for (size_t Index = 0; Index < InScene.Objects.size(); ++Index)
				{
					const FObject& Object = InScene.Objects[Index];

					ImGui::TableNextColumn();

					const bool bIsSelected = (SelectedObject == static_cast<int32_t>(Index));
					const std::string Label = GetObjectLabel(Object.ObjectType, Index);

					// Clicking an item makes it the selected object
					if (ImGui::Selectable(Label.c_str(), bIsSelected, 0, ImVec2(80.0f, 0.0f)))
					{
						SelectedObject = static_cast<int32_t>(Index);
					}
				}

				for (size_t Index = 0; Index < InScene.Lights.size(); ++Index)
				{
					const FLight& Light = InScene.Lights[Index];

					ImGui::TableNextColumn();

					const bool bIsSelected = (SelectedObject == static_cast<int32_t>(Index));
					const std::string Label = GetObjectLabel(Light.Type, Index);

					// Clicking an item makes it the selected object
					if (ImGui::Selectable(Label.c_str(), bIsSelected, 0, ImVec2(80.0f, 0.0f)))
					{
						SelectedObject = static_cast<int32_t>(Index);
					}
				}*/
				ImGui::EndTable();
			}
		}
		ImGui::EndChild();
	}
}

void FImGuiLayer::AddObjectOnScene(FScene& InScene)
{
	ImGui::Separator();

	// New objects spawn 10 units in front of the camera so they are immediately visible
	const glm::vec3 CameraPos = InScene.MainCamera.GetTransform().Position;
	const glm::vec3 CameraForwardVector = InScene.MainCamera.GetTransform().GetFrontVector();
	const glm::vec3 SpawnObjectPos = CameraPos + CameraForwardVector * 10.0f;
	
	FSelectionType SelectObject;
	
	// NOTE: positional aggregate init - it depends on the field order of FSceneObject,
	// so adding / reordering fields there will silently break these lines
	if (ImGui::Button("Add Light"))
	{
		InScene.Lights.push_back({ { SpawnObjectPos } });
		FLight Light = InScene.Lights.back();
		SelectObject = GetObjectLabel(Light.Type, InScene.Lights.size() - 1);
	}

	ImGui::SameLine();
	if (ImGui::Button("Add Cube"))
	{
		InScene.Objects.push_back({ { SpawnObjectPos } });
		FObject Object = InScene.Objects.back();
		SelectObject = GetObjectLabel(Object.ObjectType, InScene.Lights.size() - 1);
	}
	
	Selections.emplace_back(SelectObject);
	SelectedObject = static_cast<int32_t>(Selections.size()) - 1; // Select a new one
}

void FImGuiLayer::RemoveObjectOnScene(FScene& InScene)
{
	// Puts the button on the same row as "Add Light" / "Add Cube" (relies on being called right after AddObjectOnScene)
	ImGui::SameLine();

	// The last remaining object can't be removed (button is greyed out)
	ImGui::BeginDisabled(InScene.Objects.size() <= 1);
	if (ImGui::Button("Remove Object"))
	{
		if (Selections[SelectedObject].Type == EImGuiObjectType::Light)
		{
			const uint32_t Index = Selections[SelectedObject].Index;
			InScene.Lights.erase(InScene.Lights.begin() + Index);
		}
		else if (Selections[SelectedObject].Type == EImGuiObjectType::Cube)
		{
			const uint32_t Index = Selections[SelectedObject].Index;
			InScene.Objects.erase(InScene.Objects.begin() + Index);
			
		}
		Selections.erase(Selections.begin() + SelectedObject);

		// If the last element was removed, move the selection back to the new last one
		if (SelectedObject >= static_cast<int32_t>(Selections.size()))
		{
			SelectedObject = static_cast<int32_t>(Selections.size()) - 1;
		}
		
		/*if (SelectedObject >= 0 && SelectedObject < static_cast<int32_t>(InScene.Objects.size()))
		{
			InScene.Objects.erase(InScene.Objects.begin() + SelectedObject);

			// If the last element was removed, move the selection back to the new last one
			if (SelectedObject >= static_cast<int32_t>(InScene.Objects.size()))
			{
				SelectedObject = static_cast<int32_t>(InScene.Objects.size()) - 1;
			}
		}

		if (SelectedObject >= 0 && SelectedObject < static_cast<int32_t>(InScene.Lights.size()))
		{
			InScene.Lights.erase(InScene.Lights.begin() + SelectedObject);

			// If the last element was removed, move the selection back to the new last one
			if (SelectedObject >= static_cast<int32_t>(InScene.Lights.size()))
			{
				SelectedObject = static_cast<int32_t>(InScene.Lights.size()) - 1;
			}
		}*/
	}
	ImGui::EndDisabled();
}

void FImGuiLayer::ImGuiRenderSettings(FRenderSettings& InRenderSettings)
{
	ImGui::Separator();
	ImGui::ColorEdit3("Background", InRenderSettings.BackgroundColor);

	ImGui::Separator();
	ImGui::Checkbox("Wireframe", &InRenderSettings.bWireframe);
	ImGui::SliderFloat("Ambient Strength", &InRenderSettings.AmbientStrength, 0.0f, 1.0f);
}

void FImGuiLayer::ImGuiCamera(FCamera& InCamera)
{
	if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
	{
		glm::vec3 CameraPosition = InCamera.GetTransform().Position;
		if (ImGui::DragFloat3("Camera Position", &CameraPosition.x, 0.5f))
		{
			InCamera.GetTransform().Position = CameraPosition;
		}

		// Movement speed and mouse sensitivity
		float CameraSpeed = InCamera.GetSpeed();
		if (ImGui::SliderFloat("Camera Speed", &CameraSpeed, 0.5f, 100.f))
		{
			InCamera.SetSpeed(CameraSpeed);
		}

		float CameraSensitivity = InCamera.GetSensitivity();
		if (ImGui::SliderFloat("Sensitivity", &CameraSensitivity, 0.01f, 1.0f))
		{
			InCamera.SetSensitivity(CameraSensitivity);
		}

		// Vertical field of view, in degrees
		float CameraFov = InCamera.GetFov();
		if (ImGui::SliderFloat("Fov", &CameraFov, 1.0f, 90.0f))
		{
			InCamera.SetFov(CameraFov);
		}

		// Orientation in degrees. Pitch is limited to +-89 to avoid gimbal flip at the poles
		float CameraPitch = InCamera.GetTransform().GetPitch();
		if (ImGui::SliderFloat("Pitch", &CameraPitch, -89.0f, 89.0f))
		{
			InCamera.GetTransform().SetPitch(CameraPitch);
		}

		float CameraYaw = InCamera.GetTransform().GetYaw();
		if (ImGui::SliderFloat("Yaw", &CameraYaw, -180.0f, 180.0f))
		{
			InCamera.GetTransform().SetYaw(CameraYaw);
		}

		// Full-width button (negative width = stretch to the right edge)
		if (ImGui::Button("Reset Camera", ImVec2(-1.0f, 0.0f)))
		{
			InCamera.ResetToDefaults();
		}
		ImGui::NewLine();
	}
}

FSelectionType FImGuiLayer::GetObjectLabel(const EObjectType& InObjectType, const size_t InIndex)
{
	FSelectionType Selection;

	switch (InObjectType)
	{
		case EObjectType::Light:
		{
			Selection.Type = EImGuiObjectType::Light;
			Selection.Prefix = "Light_";
			break;
		}
		case EObjectType::Cube:
		{
			Selection.Type = EImGuiObjectType::Cube;
			Selection.Prefix = "Cube_";
			break;
		}
		case EObjectType::Model:
		{
			Selection.Type = EImGuiObjectType::Model;
			Selection.Prefix = "Model_";
			break;
		}
		default:
		{
			Selection.Type = EImGuiObjectType::None;
			Selection.Prefix = "NoName_";
			break;
		}
	}

	Selection.Index = InIndex;
	Selection.Prefix = Selection.Prefix + std::to_string(InIndex);

	return Selection;
}
