#pragma once
#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct FVertex
{
	glm::vec3 Position = glm::vec3(0.0f);
	glm::vec3 Normal = glm::vec3(0.0f);
	glm::vec2 TexCoords = glm::vec2(0.0f);
};

// A single chunk of geometry that owns its own VAO/VBO/EBO.
// A model is built out of several of these, usually one per material.
class FMesh
{
public:
	FMesh(std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices);

	FMesh(const FMesh& InOther) = delete;
	FMesh& operator=(const FMesh& InOther) = delete;
	FMesh(FMesh&& InOther) noexcept;
	FMesh& operator=(FMesh&& InOther) noexcept;

	~FMesh();

	void Draw() const;

private:
	void SetupMesh();

	std::vector<FVertex> Vertices;
	std::vector<uint32_t> Indices;

	uint32_t Vao = 0;
	uint32_t Vbo = 0;
	uint32_t Ebo = 0;
};
