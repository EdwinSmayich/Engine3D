#pragma once
#include <string>
#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

class FShader;

enum class ETextureType : uint8_t
{
	None,
	Diffuse,
	Specular,
	Emission,

	Count
};

struct FVertex
{
	glm::vec3 Position = glm::vec3(0.0f);
	glm::vec3 Normal = glm::vec3(0.0f);
	glm::vec2 TexCoords = glm::vec2(0.0f);
};

struct FTexture
{
	std::string Path;
	uint32_t Id = 0;
	ETextureType Type = ETextureType::None;
};

// A single chunk of geometry that owns its own VAO/VBO/EBO.
// A model is built out of several of these, usually one per material.
class FMesh
{
public:
	FMesh(std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices, std::vector<FTexture> InTextures);

	FMesh(const FMesh& InOther) = delete;
	FMesh& operator=(const FMesh& InOther) = delete;
	FMesh(FMesh&& InOther) noexcept;
	FMesh& operator=(FMesh&& InOther) noexcept;

	~FMesh();

	void Draw(const FShader& InShader) const;

private:
	void SetupMesh();
	[[nodiscard]] static const char* GetUniformName(ETextureType InType);

	std::vector<FVertex> Vertices;
	std::vector<uint32_t> Indices;
	std::vector<FTexture> Textures;

	uint32_t Vao = 0;
	uint32_t Vbo = 0;
	uint32_t Ebo = 0;
};
