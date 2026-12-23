#pragma once
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <string>
#include <glm/vec2.hpp>

struct FScene;

struct FWindow
{
	FWindow() = default;
	~FWindow() = default;
	FWindow(const FWindow&) = delete;
	FWindow& operator=(const FWindow&) = delete;

	[[nodiscard]] bool CreateWindow(const std::string& InWindowName, int32_t InWidth, int32_t InHeight);
	void MakeContextCurrent() const;
	[[nodiscard]] bool GladLoadGl() const;
	void Shutdown();

	static void FrameBufferSizeCallback(GLFWwindow* InWindow, int32_t InWidth, int32_t InHeight);

	[[nodiscard]] int32_t GetWidth() const
	{
		return WidthScreen;
	}

	[[nodiscard]] int32_t GetHeight() const
	{
		return HeightScreen;
	}

	[[nodiscard]] float GetAspectRatio() const
	{
		return static_cast<float>(WidthScreen) / static_cast<float>(HeightScreen);
	}

	[[nodiscard]] glm::vec2 GetCenterScreen() const
	{
		return glm::vec2(static_cast<float>(WidthScreen) * 0.5f, static_cast<float>(HeightScreen) * 0.5f);
	}

	[[nodiscard]] GLFWwindow* GetWindowPtr() const
	{
		return Window;
	}

private:
	// Screen settings
	int32_t WidthScreen = 1920;
	int32_t HeightScreen = 1200;

	GLFWwindow* Window = nullptr;
};
