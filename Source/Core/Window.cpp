#include "Window.h"
#include <iostream>

bool FWindow::CreateWindow(const std::string& InWindowName, const int32_t InWidth, const int32_t InHeight)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHintString(GLFW_X11_CLASS_NAME, InWindowName.c_str());
	glfwWindowHintString(GLFW_WAYLAND_APP_ID, InWindowName.c_str());

	Window = glfwCreateWindow(InWidth, InHeight, InWindowName.c_str(), nullptr, nullptr);
	if (!Window)
	{
		std::cerr << "Failed to create GLFW window\n";
		return false;
	}

	glfwSetWindowUserPointer(Window, this);
	glfwGetFramebufferSize(Window, &WidthScreen, &HeightScreen);
	glfwSetFramebufferSizeCallback(Window, FrameBufferSizeCallback);

	return true;
}

void FWindow::MakeContextCurrent() const
{
	glfwMakeContextCurrent(Window);
}

bool FWindow::GladLoadGl() const
{
	const int32_t Version = gladLoadGL(glfwGetProcAddress);
	if (!Version)
	{
		std::cerr << "Failed to initialize OpenGL context (GLAD)\n";
		return false;
	}
	return true;
}

void FWindow::Shutdown()
{
	if (Window != nullptr)
	{
		glfwDestroyWindow(Window);
		Window = nullptr;
	}
}

float FWindow::GetAspectRatio() const
{
	if (WidthScreen <= 0 || HeightScreen <= 0)
	{
		return 1.0f;
	}

	return static_cast<float>(WidthScreen) / static_cast<float>(HeightScreen);
}

void FWindow::FrameBufferSizeCallback(GLFWwindow* InWindow, const int32_t InWidth, const int32_t InHeight)
{
	auto* Self = static_cast<FWindow*>(glfwGetWindowUserPointer(InWindow));
	Self->WidthScreen = InWidth;
	Self->HeightScreen = InHeight;
}
