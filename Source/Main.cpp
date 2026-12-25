#include "Core/Application.h"

int main()
{
	FApplication Application;
	if (!Application.Initialize("Engine3D", 1920, 1080))
	{
		return EXIT_FAILURE;
	}

	Application.Run();

	Application.Shutdown();

	return EXIT_SUCCESS;
}
