#pragma once
#include <array>
#include "GLFW/glfw3.h"
#include <glm/vec2.hpp>

enum class EKeyType : uint16_t
{
	None = 0,
	W = GLFW_KEY_W,
	A = GLFW_KEY_A,
	S = GLFW_KEY_S,
	D = GLFW_KEY_D,
	E = GLFW_KEY_E,
	Q = GLFW_KEY_Q,
	Space = GLFW_KEY_SPACE,
	Escape = GLFW_KEY_ESCAPE,
	LeftAlt = GLFW_KEY_LEFT_ALT
};

enum class EMouseButton : uint8_t
{
	Left = GLFW_MOUSE_BUTTON_LEFT,
	Right = GLFW_MOUSE_BUTTON_RIGHT,
	Middle = GLFW_MOUSE_BUTTON_MIDDLE
};

enum class ECursorMode : int32_t
{
	Normal = GLFW_CURSOR_NORMAL,
	Hidden = GLFW_CURSOR_HIDDEN,
	Disabled = GLFW_CURSOR_DISABLED
};

class FInput
{
public:
	FInput() = default;
	~FInput();
	FInput(const FInput&) = delete;
	FInput& operator=(const FInput&) = delete;

	[[nodiscard]] bool Initialize(GLFWwindow* InWindow);
	void Update(); // Once per frame, after glfwPollEvents()

	// clang-format off
	// static void MouseCursorPosCallback (GLFWwindow* InWindow, double InPosX,     double  InPosY);
	// static void MouseButtonCallback    (GLFWwindow* InWindow, int32_t InButton,  int32_t InAction, int32_t /*Mods*/);
	// void ProcessInput                  (GLFWwindow* InWindow, float InDeltaTime) const;
	// clang-format on

	void SetCursorMode(ECursorMode InMode);

	bool IsKeyDown(EKeyType InKey) const;          // hold
	bool WasKeyJustPressed(EKeyType InKey) const;  // pressed exactly in this frame
	bool WasKeyJustReleased(EKeyType InKey) const; // released in this very frame

	bool IsMouseButtonDown(EMouseButton InButton) const;
	bool WasMouseButtonJustPressed(EMouseButton InButton) const;
	bool WasMouseButtonJustReleased(EMouseButton InButton) const;

	float GetScrollDelta() const
	{
		return ScrollDelta;
	}

	glm::vec2 GetMousePosition() const
	{
		return MousePosition;
	}

	glm::vec2 GetMouseDelta() const
	{
		return MouseDelta;
	}

private:
	static void ScrollCallback(GLFWwindow* InWindow, double InOffsetX, double InOffsetY);

	static constexpr size_t KeyCount = static_cast<size_t>(GLFW_KEY_LAST) + 1;
	static constexpr size_t MouseButtonCount = static_cast<size_t>(GLFW_MOUSE_BUTTON_LAST) + 1;

	GLFWwindow* Window = nullptr;

	std::array<bool, KeyCount> CurrentKeys{};
	std::array<bool, KeyCount> PreviousKeys{};
	std::array<bool, MouseButtonCount> CurrentButtons{};
	std::array<bool, MouseButtonCount> PreviousButtons{};

	glm::vec2 MousePosition{ 0.0f };
	glm::vec2 MouseDelta{ 0.0f };

	float ScrollDelta = 0.0f;
	float AccumulatedScroll = 0.0f; // typed in callback, taken into Update

	bool bFirstMouse = true;
	bool bInitialize = false;
};
