#pragma once

struct FGlfwLibrary
{
	FGlfwLibrary() = default;
	~FGlfwLibrary() = default;
	FGlfwLibrary(const FGlfwLibrary&) = delete;
	FGlfwLibrary& operator=(const FGlfwLibrary&) = delete;

	[[nodiscard]] bool Initialize() const;
	void Shutdown() const;
};
