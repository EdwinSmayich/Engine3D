#pragma once
#include <glm/mat4x4.hpp>
#include "Core/Materials.h"
#include "Renderer/Shader/Shader.h"
#include "Scene/Model/Mesh.h"
#include "Renderer/Model/RenderModel.h"

struct FRenderView;
using GLFWwindow = struct GLFWwindow;

struct FDrawItem
{
	uint64_t Key;
	glm::mat4 Model;
	uint16_t ShaderID;
	uint16_t MaterialID;
	uint16_t MeshID;
};

class FRenderer
{
public:
	FRenderer() = default;
	~FRenderer() = default;
	FRenderer(const FRenderer&) = delete;
	FRenderer& operator=(const FRenderer&) = delete;

	[[nodiscard]] bool Initialize();
	void SubmitModel(uint16_t InModelID, const glm::mat4& InModel);
	void RenderFrame(const FRenderView& InRenderView);
	void Shutdown();

	[[nodiscard]] uint16_t GetCubeModelID() const
	{
		return CubeModelID;
	}

	[[nodiscard]] uint16_t GetLightModelID() const
	{
		return LightModelID;
	}

private:
	void UpdateRenderSettings(const FRenderView& InRenderView) const;
	void Submit(uint16_t InShaderID, uint16_t InMeshID, uint16_t InMaterialID, const glm::mat4& InModel);
	void BindMaterial(const FShader& InShader, const FMaterial& InMaterial) const;
	[[nodiscard]] uint16_t CreateModel(std::vector<FModelPart> InModelParts);
	[[nodiscard]] uint16_t CreateShader(const std::string& InVertexPath, const std::string& InFragmentPath);
	[[nodiscard]] uint16_t CreateMaterial(const FMaterial& InMaterial);
	[[nodiscard]] uint16_t CreateMesh(std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices);
	[[nodiscard]] static uint64_t MakeDrawKey(uint16_t InShaderID, uint16_t InMaterialID, uint16_t InMeshID);
	[[nodiscard]] FTexture& MakeTexture(const char* InPath, ETextureType InType);

	FMaterialLibrary MaterialLibrary;

	std::vector<FRenderModel> Models;
	std::vector<FDrawItem> DrawList;
	std::vector<FShader> Shaders;
	std::vector<FMesh> Meshes;
	std::vector<FMaterial> Materials;

	std::vector<FTexture> Textures;
	std::vector<FVertex> Vertices;
	std::vector<uint32_t> Indices;

	static constexpr uint16_t InvalidID = UINT16_MAX;
	uint16_t LitShaderID = UINT16_MAX;
	uint16_t CubeMeshID = UINT16_MAX;
	uint16_t CrateMaterialID = UINT16_MAX;
	uint16_t CubeModelID = UINT16_MAX;
	uint16_t LightMaterialID = UINT16_MAX;
	uint16_t LightModelID = UINT16_MAX;
	uint32_t WhiteTexture = UINT16_MAX;
};
