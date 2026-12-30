#include "Application.h"
#include <imgui.h>
#include "SceneObject.h"

bool FApplication::Initialize(const std::string& InWindowName, const int32_t InWidth, const int32_t InHeight)
{
	if (!GlfwContext.Initialize())
	{
		return false;
	}
	if (!Window.CreateWindow(InWindowName, InWidth, InHeight))
	{
		Shutdown();
		return false;
	}

	Window.MakeContextCurrent();

	if (!Window.GladLoadGl())
	{
		Shutdown();
		return false;
	}
	if (!Input.Initialize(Window.GetWindowPtr()))
	{
		Shutdown();
		return false;
	}
	Input.SetCursorMode(ECursorMode::Disabled);

	Scene.Initialize();

	if (!Renderer.Initialize())
	{
		Shutdown();
		return false;
	}
	if (!ImGuiLayer.Initialize(Window.GetWindowPtr(), Scene))
	{
		Shutdown();
		return false;
	}

	return true;
}

void FApplication::Run()
{
	float LastFrame = static_cast<float>(glfwGetTime());
	while (!glfwWindowShouldClose(Window.GetWindowPtr()))
	{
		// Per-frame time logic
		const float CurrentFrame = static_cast<float>(glfwGetTime());
		const float DeltaTime = CurrentFrame - LastFrame;
		LastFrame = CurrentFrame;

		if (Window.GetWidth() <= 0 || Window.GetHeight() <= 0)
		{
			glfwWaitEvents();
			LastFrame = static_cast<float>(glfwGetTime());
			continue;
		}

		InputUpdate(DeltaTime);

		/*for (const FLight& Light : Lights)
		{
			Renderer.Submit(
				Renderer.GetShaderID(),
				Renderer.GetEmeraldMaterialID(),
				Renderer.GetCubeMeshID(),
				Light.Transform.GetMatrix());
		}*/

		for (const FObject& Object : Scene.Objects)
		{
			Renderer.Submit(
				Renderer.GetShaderID(),
				Renderer.GetCrateMaterialID(),
				Renderer.GetCubeMeshID(),
				Object.Transform.GetMatrix());
		}

		Renderer.RenderFrame(BuildRenderView());

		ImGuiLayer.Run(Scene, RenderSettings);

		glfwSwapBuffers(Window.GetWindowPtr());
		glfwPollEvents();
	}

	// Context.MainCamera.CalculateMatrixSpace(Window.GetWidth(), Window.GetHeight());
	/*// Lighting cube
		// ===================================================================================================
		LightingCubeShader.Use();
		LightingCubeShader.SetMat4("uProjection", Projection);
		LightingCubeShader.SetMat4("uView", View);

		// Render light cubes
		for (size_t Index = 0; Index < Ctx->SceneObjects.size(); ++Index)
		{
			if (Ctx->SceneObjects[Index].ObjectType != EObjectType::Light)
			{
				continue;
			}

			const bool bSelected = (std::cmp_equal(Index, Ctx->SelectedObject));
			const float LampScale = bSelected ? 0.32f : 0.2f; // The selected one is noticeably larger

			FSceneObject& Light = Ctx->SceneObjects[Index];
			LightingCubeShader.SetVec3("uLightColor", bSelected ? glm::vec3(1.0f) : Light.LightData.Color);

			if (Light.LightData.bAnimateLight)
			{
				constexpr float Speed = 3.0f;
				Light.Transform.Position.y = glm::sin(CurrentFrame * Speed) * 7.0f;
				Light.Transform.Position.z = -(glm::cos(CurrentFrame * Speed) * 0.5f + 0.5f) * 7.0f;
			}

			glm::mat4 LightModelMatrix = Light.Transform.GetMatrix();
			LightModelMatrix = glm::scale(LightModelMatrix, glm::vec3(LampScale));
			LightingCubeShader.SetMat4("uModel", LightModelMatrix);

			LightCubeMesh.Draw(LightingCubeShader);
		}

		// Cubes/Containers properties
		// ===================================================================================================
		CubeShader.Use();
		CubeShader.SetMat4("uProjection", Projection);
		CubeShader.SetMat4("uView", View);

		// Material properties
		const FMaterial& Material = Ctx->Materials.Get("Emerald");
		CubeShader.SetFloat("uMaterial.Shininess", Material.Shininess);

		// Lighting
		CubeShader.SetVec3("uViewPos", Ctx->MainCamera.GetTransform().Position);

		GLint LightIndex = 0;

		for (const auto& SceneObject : Ctx->SceneObjects)
		{
			if (SceneObject.ObjectType != EObjectType::Light)
			{
				continue;
			}

			const FLight& ObjLightData = SceneObject.LightData;
			const std::string Base = "uLights[" + std::to_string(LightIndex) + "]";
			CubeShader.SetVec3(Base + ".Position", glm::vec3(SceneObject.Transform.Position));
			CubeShader.SetVec3(Base + ".Direction", glm::vec3(ObjLightData.Direction));
			CubeShader.SetVec3(Base + ".Color", glm::vec3(ObjLightData.Color));
			CubeShader.SetFloat(Base + ".Constant", ObjLightData.Constant);
			CubeShader.SetFloat(Base + ".Linear", ObjLightData.Linear);
			CubeShader.SetFloat(Base + ".Quadratic", ObjLightData.Quadratic);
			CubeShader.SetFloat(Base + ".InnerCutoff", ObjLightData.InnerCutoff);
			CubeShader.SetFloat(Base + ".OuterCutoff", ObjLightData.OuterCutoff);
			CubeShader.SetInt(Base + ".LightingType", static_cast<int>(ObjLightData.LightingType));

			++LightIndex;
		}
		CubeShader.SetInt("uLightCount", LightIndex);
		CubeShader.SetFloat("uAmbientStrength", Ctx->Settings.AmbientStrength);

		// Render cubes
		for (FSceneObject& Obj : Ctx->SceneObjects)
		{
			if (Obj.ObjectType == EObjectType::Light)
			{
				continue;
			}

			if (Obj.ObjectType == EObjectType::Cube)
			{
				// World/Model transformation
				const float AngularSpeed = glm::radians(45.0f) * DeltaTime;
				const glm::quat DeltaRotation =
					glm::angleAxis(AngularSpeed, glm::normalize(glm::vec3(1.0f, 0.0f, 0.0f)));
				Obj.Transform.Rotation = glm::normalize(DeltaRotation * Obj.Transform.Rotation);
			}

			const glm::mat4 Model = Obj.Transform.GetMatrix();
			CubeShader.SetMat4("uModel", Model);

			// Normal Matrix
			const glm::mat3 NormalMatrix = glm::mat3(glm::transpose(glm::inverse(Model)));
			CubeShader.SetMat3("uNormalMatrix", NormalMatrix);

			if (Obj.ObjectType == EObjectType::Cube)
			{
				ContainerMesh.Draw(CubeShader);
			}
			else if (Obj.ObjectType == EObjectType::Model)
			{
				if (Obj.ModelIndex >= 0 && Obj.ModelIndex < static_cast<GLint>(Ctx->Models.size()))
				{
					Ctx->Models[static_cast<size_t>(Obj.ModelIndex)].Draw(CubeShader);
				}
			}
		}

		// ImGuizmo render
		if (!Ctx->SceneObjects.empty())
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
		}
	}*/
}

void FApplication::Shutdown()
{
	ImGuiLayer.Shutdown();
	Renderer.Shutdown();
	Window.Shutdown();
	GlfwContext.Shutdown();
}

void FApplication::InputUpdate(const float InDeltaTime)
{
	// Input
	Input.Update();

	if (!bCursorModeActive && !ImGui::GetIO().WantCaptureMouse && !ImGui::GetIO().WantCaptureKeyboard)
	{
		Scene.MainCamera.Update(Input, InDeltaTime);
	}
	if (Input.WasKeyJustPressed(EKeyType::LeftAlt))
	{
		bCursorModeActive = !bCursorModeActive;
		const ECursorMode CursorMode = bCursorModeActive ? ECursorMode::Normal : ECursorMode::Disabled;
		Input.SetCursorMode(CursorMode);
	}
}

FRenderView FApplication::BuildRenderView()
{
	FRenderView RenderView;
	RenderView.Lights = Scene.Lights;
	RenderView.Projection = Scene.MainCamera.GetProjectionMatrix(Window.GetAspectRatio());
	RenderView.View = Scene.MainCamera.GetViewMatrix();
	RenderView.ViewPosition = Scene.MainCamera.GetTransform().Position;
	RenderView.RenderSettings = RenderSettings;
	RenderView.WidthScreen = Window.GetWidth();
	RenderView.HeightScreen = Window.GetHeight();

	return RenderView;
}
