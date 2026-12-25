#include "Input.h"

#include <unordered_map>

namespace
{
std::unordered_map<GLFWwindow*, FInput*> GInputRegistry;
}

FInput::~FInput()
{
	if (!bInitialize)
	{
		return;
	}

	if (Window != nullptr)
	{
		GInputRegistry.erase(Window);
	}
	bInitialize = false;
}

bool FInput::Initialize(GLFWwindow* InWindow)
{
	if (!InWindow)
	{
		return false;
	}

	Window = InWindow;
	GInputRegistry[Window] = this;
	glfwSetScrollCallback(Window, ScrollCallback);

	bInitialize = true;
	return true;
}

void FInput::Update()
{
	PreviousKeys = CurrentKeys;
	PreviousButtons = CurrentButtons;

	// Keys with code < GLFW_KEY_SPACE in GLFW don't exist (glGetKey will give an error)
	for (size_t Key = GLFW_KEY_SPACE; Key < CurrentKeys.size(); ++Key)
	{
		CurrentKeys[Key] = glfwGetKey(Window, static_cast<int32_t>(Key)) == GLFW_PRESS;
	}

	for (size_t Button = 0; Button < CurrentButtons.size(); ++Button)
	{
		CurrentButtons[Button] = glfwGetMouseButton(Window, static_cast<int32_t>(Button)) == GLFW_PRESS;
	}

	double PosX = 0.0;
	double PosY = 0.0;
	glfwGetCursorPos(Window, &PosX, &PosY);
	const glm::vec2 NewPosition = glm::vec2(static_cast<float>(PosX), static_cast<float>(PosY));

	MouseDelta = bFirstMouse ? glm::vec2(0.0f) : NewPosition - MousePosition;
	MousePosition = NewPosition;
	bFirstMouse = false;

	ScrollDelta = AccumulatedScroll;
	AccumulatedScroll = 0.0f;
}

void FInput::SetCursorMode(const ECursorMode InMode)
{
	glfwSetInputMode(Window, GLFW_CURSOR, static_cast<int32_t>(InMode));
	bFirstMouse = true;
}

bool FInput::IsKeyDown(const EKeyType InKey) const
{
	return CurrentKeys[static_cast<size_t>(InKey)];
}

bool FInput::WasKeyJustPressed(const EKeyType InKey) const
{
	const size_t Index = static_cast<size_t>(InKey);
	return CurrentKeys[Index] && !PreviousKeys[Index];
}

bool FInput::WasKeyJustReleased(const EKeyType InKey) const
{
	const size_t Index = static_cast<size_t>(InKey);
	return !CurrentKeys[Index] && PreviousKeys[Index];
}

bool FInput::IsMouseButtonDown(const EMouseButton InButton) const
{
	return CurrentButtons[static_cast<size_t>(InButton)];
}

bool FInput::WasMouseButtonJustPressed(const EMouseButton InButton) const
{
	const size_t Index = static_cast<size_t>(InButton);
	return CurrentButtons[Index] && !PreviousButtons[Index];
}

bool FInput::WasMouseButtonJustReleased(const EMouseButton InButton) const
{
	const size_t Index = static_cast<size_t>(InButton);
	return !CurrentButtons[Index] && PreviousButtons[Index];
}

void FInput::ScrollCallback(GLFWwindow* InWindow, double, const double InOffsetY)
{
	const auto It = GInputRegistry.find(InWindow);
	if (It != GInputRegistry.end())
	{
		It->second->AccumulatedScroll += static_cast<float>(InOffsetY);
	}
}

//void FInput::MouseCursorPosCallback(GLFWwindow* InWindow, const double InPosX, const double InPosY)
//{
/*auto* Ctx = static_cast<FAppContext*>(glfwGetWindowUserPointer(InWindow));

	if (Ctx->bCursorModeActive)
	{
		if (Ctx->bDraggingObject)
		{
			if (glfwGetMouseButton(InWindow, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS)
			{
				Ctx->bDraggingObject = false;
			}
			else
			{
				int32_t W = 0;
				int32_t H = 0;
				glfwGetWindowSize(InWindow, &W, &H); // that exact current size
				const glm::vec3 Ray = Math::ScreenToWorldRay(InPosX, InPosY, W, H, Ctx->Projection, Ctx->View);

				const glm::vec3 O = Ctx->MainCamera.GetTransform().Position;
				const glm::vec3 N = Ctx->MainCamera.GetTransform().GetFrontVector(); // the plane is facing the camera
				const glm::vec3 P =
					Ctx->SceneObjects[Ctx->SelectedObject].Transform.Position; // passes through the lamp

				glm::vec3 Hit;
				if (Math::RayHitsPlane(O, Ray, P, N, Hit))
				{
					Ctx->SceneObjects[Ctx->SelectedObject].Transform.Position = Hit; // The lamp follows the cursor
				}
			}
		}

		Ctx->bFirstMouse = true;
		return;
	}

	if (Ctx->bFirstMouse)
	{
		Ctx->LastX = static_cast<float>(InPosX);
		Ctx->LastY = static_cast<float>(InPosY);
		Ctx->bFirstMouse = false;
		return;
	}

	const float OffsetX = static_cast<float>(InPosX) - Ctx->LastX;
	const float OffsetY =
		Ctx->LastY - static_cast<float>(InPosY); // Reversed since y-coordinates range from bottom to top

	Ctx->LastX = static_cast<float>(InPosX);
	Ctx->LastY = static_cast<float>(InPosY);

	Ctx->MainCamera.ProcessMouseMovement(OffsetX, OffsetY, GL_TRUE);*/
//}

/*void FInput::MouseButtonCallback(GLFWwindow* InWindow, const GLint InButton, GLint InAction, GLint Mods)
{
	auto* Ctx = static_cast<FAppContext*>(glfwGetWindowUserPointer(InWindow));

	// clang-format off
        if (InButton != GLFW_MOUSE_BUTTON_LEFT) { return; }
        if (InAction == GLFW_RELEASE)
        {
        	Ctx->bDraggingObject = false;
            return;
        }
        if (InAction != GLFW_PRESS)          { return; }
        if (!Ctx->bCursorModeActive)         { return; }
        if (ImGui::GetIO().WantCaptureMouse) { return; }
        if (ImGuizmo::IsOver())              { return; }
	// clang-format on

	double MouseX = 0;
	double MouseY = 0;
	glfwGetCursorPos(InWindow, &MouseX, &MouseY);

	int32_t Width = 0;
	int32_t Height = 0;
	glfwGetWindowSize(InWindow, &Width, &Height);

	const glm::vec3 Ray = Math::ScreenToWorldRay(MouseX, MouseY, Width, Height, Ctx->Projection, Ctx->View);
	const glm::vec3 O = Ctx->MainCamera.GetTransform().Position;
	int32_t Hit = 0;
	float Nearest = std::numeric_limits<float>::max();

	for (size_t Index = 0; Index < Ctx->SceneObjects.size(); ++Index)
	{
		float T = 0;
		if (Math::RayHitsSphere(
				O, Ray, Ctx->SceneObjects[Index].Transform.Position, Ctx->SceneObjects[Index].BoundingRadius, T)
			&& T < Nearest)
		{
			Nearest = T; // This hit is closer than the previous ones
			Hit = static_cast<int32_t>(Index);
		}
	}

	if (Hit != 0)
	{
		Ctx->SelectedObject = Hit; // chose the lamp that the beam hit
		Ctx->bDraggingObject = true;
	}
}#1#*/

/*void FInput::ScrollCallback(GLFWwindow* InWindow, GLdouble, GLdouble InOffsetY)
{
	if (ImGui::GetIO().WantCaptureMouse)
	{
		return;
	}

	auto* Ctx = static_cast<FAppContext*>(glfwGetWindowUserPointer(InWindow));
	Ctx->MainCamera.ProcessMouseScroll(static_cast<GLfloat>(InOffsetY));
}*/

// Process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
//void FInput::ProcessInput(GLFWwindow* InWindow, const GLfloat InDeltaTime) const
//{
/*auto* Ctx = static_cast<FAppContext*>(glfwGetWindowUserPointer(InWindow));

	if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(Window, GLFW_TRUE);
	}
	// Place the cursor over the ImGui interface menu
	static bool bTapPressedLastFrame = false;
	const bool bTapPressedNow = (glfwGetKey(Window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS);

	if (bTapPressedNow && !bTapPressedLastFrame)
	{
		Ctx->bCursorModeActive = !Ctx->bCursorModeActive;

		if (Ctx->bCursorModeActive)
		{
			glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
			glfwSetCursorPos(Window, GetCenterScreen().x, GetCenterScreen().y);
			Ctx->bFirstMouse = true;
		}
		else
		{
			glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
			Ctx->bFirstMouse = true;
			Ctx->bDraggingObject = false;
		}
	}

	bTapPressedLastFrame = bTapPressedNow;

	if (Ctx->bCursorModeActive)
	{
		return;
	}

	// Camera movement
	if (glfwGetKey(Window, GLFW_KEY_W) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Forward, InDeltaTime);
	}
	if (glfwGetKey(Window, GLFW_KEY_S) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Backward, InDeltaTime);
	}
	if (glfwGetKey(Window, GLFW_KEY_E) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Up, InDeltaTime);
	}
	if (glfwGetKey(Window, GLFW_KEY_Q) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Down, InDeltaTime);
	}
	if (glfwGetKey(Window, GLFW_KEY_D) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Right, InDeltaTime);
	}
	if (glfwGetKey(Window, GLFW_KEY_A) == GLFW_PRESS)
	{
		Ctx->MainCamera.ProcessKeyboard(ECameraMovementType::Left, InDeltaTime);
	}*/
//}
