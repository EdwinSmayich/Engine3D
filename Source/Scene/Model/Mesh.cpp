#include "Mesh.h"
#include <glad/gl.h>
#include "Renderer/Shader/Shader.h"

FMesh::FMesh(std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices, std::vector<FTexture> InTextures)
	: Vertices(std::move(InVertices))
	, Indices(std::move(InIndices))
	, Textures(std::move(InTextures))
{
	SetupMesh();
}

FMesh::FMesh(FMesh&& InOther) noexcept
	: Vertices(std::move(InOther.Vertices))
	, Indices(std::move(InOther.Indices))
	, Textures(std::move(InOther.Textures))
	, Vao(InOther.Vao)
	, Vbo(InOther.Vbo)
	, Ebo(InOther.Ebo)
{
	InOther.Vao = 0;
	InOther.Vbo = 0;
	InOther.Ebo = 0;
}

FMesh& FMesh::operator=(FMesh&& InOther) noexcept
{
	if (this != &InOther)
	{
		glDeleteVertexArrays(1, &Vao);
		glDeleteBuffers(1, &Vbo);
		glDeleteBuffers(1, &Ebo);

		Vertices = std::move(InOther.Vertices);
		Indices = std::move(InOther.Indices);
		Textures = std::move(InOther.Textures);

		Vao = InOther.Vao;
		Vbo = InOther.Vbo;
		Ebo = InOther.Ebo;

		InOther.Vao = 0;
		InOther.Vbo = 0;
		InOther.Ebo = 0;
	}

	return *this;
}

FMesh::~FMesh()
{
	glDeleteVertexArrays(1, &Vao);
	glDeleteBuffers(1, &Vbo);
	glDeleteBuffers(1, &Ebo);
}

void FMesh::Draw(const FShader& InShader) const
{
	for (size_t Unit = 0; Unit < Textures.size(); ++Unit)
	{
		glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(Unit));
		glBindTexture(GL_TEXTURE_2D, Textures[Unit].Id);
		InShader.SetInt(GetUniformName(Textures[Unit].Type), static_cast<GLint>(Unit));
	}

	glActiveTexture(GL_TEXTURE0);

	// Draw mesh
	glBindVertexArray(Vao);
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(Indices.size()), GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);
}

void FMesh::SetupMesh()
{
	glCreateVertexArrays(1, &Vao);
	glCreateBuffers(1, &Vbo);
	glCreateBuffers(1, &Ebo);

	glNamedBufferStorage(Vbo, static_cast<GLsizeiptr>(Vertices.size() * sizeof(FVertex)), Vertices.data(), 0);
	glNamedBufferStorage(Ebo, static_cast<GLsizeiptr>(Indices.size() * sizeof(GLuint)), Indices.data(), 0);

	glVertexArrayVertexBuffer(Vao, 0, Vbo, 0, static_cast<int32_t>(sizeof(FVertex)));
	glVertexArrayElementBuffer(Vao, Ebo);

	// Position (Location = 0)
	glEnableVertexArrayAttrib(Vao, 0);
	glVertexArrayAttribFormat(Vao, 0, 3, GL_FLOAT, GL_FALSE, static_cast<uint32_t>(offsetof(FVertex, Position)));
	glVertexArrayAttribBinding(Vao, 0, 0);

	// Normal (Location = 1)
	glEnableVertexArrayAttrib(Vao, 1);
	glVertexArrayAttribFormat(Vao, 1, 3, GL_FLOAT, GL_FALSE, static_cast<uint32_t>(offsetof(FVertex, Normal)));
	glVertexArrayAttribBinding(Vao, 1, 0);

	// TexCoords UV (Location = 2)
	glEnableVertexArrayAttrib(Vao, 2);
	glVertexArrayAttribFormat(Vao, 2, 2, GL_FLOAT, GL_FALSE, static_cast<uint32_t>(offsetof(FVertex, TexCoords)));
	glVertexArrayAttribBinding(Vao, 2, 0);

	glBindVertexArray(0);
}

const char* FMesh::GetUniformName(const ETextureType InType)
{
	constexpr uint8_t TypeCount = static_cast<uint8_t>(ETextureType::Count);
	constexpr std::array<const char*, TypeCount> UniformNames = {
		"", "uMaterial.Diffuse", "uMaterial.Specular", "uMaterial.Emission"
	};

	static_assert(UniformNames.size() == TypeCount, "UniformNames size mismatch");
	static_assert(UniformNames.back() != nullptr, "Missing mapping in UniformNames");

	const uint8_t Index = static_cast<uint8_t>(InType);
	if (Index < static_cast<uint8_t>(UniformNames.size()))
	{
		return UniformNames[Index];
	}

	return "";
}
