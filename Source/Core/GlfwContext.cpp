#include "GlfwContext.h"
#include "GLFW/glfw3.h"
#include <iostream>

namespace
{
void GlfwErrorCallback(const int32_t InCode, const char* InDescription)
{
	std::cerr << "GLFW error " << InCode << ": " << InDescription << "\n";
}
}

bool FGlfwLibrary::Initialize() const
{
	glfwSetErrorCallback(GlfwErrorCallback);
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW\n";
		return false;
	}

	return true;
}

void FGlfwLibrary::Shutdown() const
{
	glfwTerminate();
}
