#include "Renderer.h"

#include "Core/Application.h"
#include "Core/Materials.h"
#include "Model/RenderModel.h"
#include "Shader/Shader.h"
#include "Texture/LoadTexture.h"
#include <algorithm>

constexpr uint32_t MaxLights = 16;

bool FRenderer::Initialize()
{
	// clang-format off
    Vertices = 
    {
      // Red facet
      // Position           // Normal            // UV
      {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
      {{1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
      {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
      {{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

      // Green facet
      // Position           // Normal            // UV
      {{-1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
      {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
      {{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
      {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},

      // Blue facet
      // Position           // Normal            // UV
      {{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
      {{1.0f, 1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
      {{1.0f, -1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
      {{1.0f, -1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

      // Yellow facet
      // Position          // Normal            // UV
      {{-1.0f, 1.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
      {{-1.0f, 1.0f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
      {{-1.0f, -1.0f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
      {{-1.0f, -1.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

      // Magenta facet
      // Position          // Normal            // UV
      {{-1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
      {{-1.0f, 1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
      {{1.0f, 1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
      {{1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},

      // White facet
      // Position          // Normal            // UV
      {{-1.0f, -1.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
      {{-1.0f, -1.0f, -1.0f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
      {{1.0f, -1.0f, -1.0f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
      {{1.0f, -1.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}}
    };
	
	Indices = 
	{
    	// Front   // Back
    	0,1,2,     4,5,6,
		0,2,3,     4,6,7,

		// Right   // Left
		8,9,10,    12,13,14,
		8,10,11,   12,14,15,

		// Top     // Bottom
		16,17,18,  20,21,22,
		16,18,19,  20,22,23
	};
	// clang-format on

	// Shader
	LitShaderID = CreateShader(SHADER_DIR "4.6.Shader.vert", SHADER_DIR "4.6.Shader.frag");
	if (LitShaderID == InvalidID)
	{
		Shutdown();
		return false;
	}

	// Mesh
	CubeMeshID = CreateMesh(Vertices, Indices);
	if (CubeMeshID == InvalidID)
	{
		Shutdown();
		return false;
	}

	// Material
	glCreateTextures(GL_TEXTURE_2D, 1, &WhiteTexture);
	glTextureStorage2D(WhiteTexture, 1, GL_RGBA8, 1, 1);
	constexpr std::array<uint8_t, 4> White = { 255, 255, 255, 255 };
	glTextureSubImage2D(WhiteTexture, 0, 0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, White.data());

	const FTexture DiffuseTexture = MakeTexture(TEXTURE_DIR "Container2.png", ETextureType::Diffuse);
	const FTexture SpecularTexture = MakeTexture(TEXTURE_DIR "Container2_Specular.png", ETextureType::Specular);
	const FTexture EmissionTexture = MakeTexture(TEXTURE_DIR "Matrix.jpg", ETextureType::Emission);

	FMaterial Crate = MaterialLibrary.MakeMaterial({});
	Crate.DiffuseMap = DiffuseTexture.Id;
	Crate.SpecularMap = SpecularTexture.Id;
	Crate.EmissionMap = EmissionTexture.Id;

	CrateMaterialID = CreateMaterial(Crate);

	if (CrateMaterialID == InvalidID)
	{
		Shutdown();
		return false;
	}

	// Cube model
	CubeModelID = CreateModel({ { CubeMeshID, CrateMaterialID } });
	if (CubeModelID == InvalidID)
	{
		Shutdown();
		return false;
	}

	// Light model
	LightMaterialID = CreateMaterial({});
	if (LightMaterialID == InvalidID)
	{
		Shutdown();
		return false;
	}

	LightModelID = CreateModel({ { CubeMeshID, LightMaterialID } });
	if (LightModelID == InvalidID)
	{
		Shutdown();
		return false;
	}

	// Lightning
	//LitLightID = CreateShader(SHADER_DIR "LightCube.vert", SHADER_DIR "LightCube.frag");
	//LitShaderID = CreateMesh(Vertices, Indices, {});

	glEnable(GL_DEPTH_TEST);
	return true;
}

void FRenderer::SubmitModel(const uint16_t InModelID, const glm::mat4& InModel)
{
	if (InModelID >= Models.size() || InModelID == InvalidID)
	{
		return;
	}

	for (const auto& [MeshID, MaterialID] : Models[InModelID].Parts)
	{
		Submit(LitShaderID, MeshID, MaterialID, InModel);
	}
}

void FRenderer::RenderFrame(const FRenderView& InRenderView)
{
	UpdateRenderSettings(InRenderView);

	std::ranges::sort(
		DrawList, [](const FDrawItem& InItemA, const FDrawItem& InItemB) { return InItemA.Key < InItemB.Key; });

	uint16_t CurrentShader = UINT16_MAX;
	uint16_t CurrentMaterial = UINT16_MAX;
	uint16_t CurrentMesh = UINT16_MAX;

	const uint32_t LightCount = glm::min(static_cast<uint32_t>(InRenderView.Lights.size()), MaxLights);

	for (const auto& Item : DrawList)
	{
		if (Item.ShaderID != CurrentShader)
		{
			CurrentShader = Item.ShaderID;
			CurrentMaterial = UINT16_MAX;
			CurrentMesh = UINT16_MAX;

			const FShader& Shader = Shaders[CurrentShader];

			Shader.Use();
			Shader.SetMat4("uProjection", InRenderView.Projection);
			Shader.SetMat4("uView", InRenderView.View);
			Shader.SetVec3("uViewPos", InRenderView.ViewPosition);
			Shader.SetFloat("uAmbientStrength", InRenderView.RenderSettings.AmbientStrength);

			for (uint32_t LightIndex = 0; LightIndex < LightCount; ++LightIndex)
			{
				const auto& [LightData, Color, Constant, Linear, Quadratic, InnerCutoff, OuterCutoff, LightingType] =
					InRenderView.Lights[LightIndex];

				const std::string Base = "uLights[" + std::to_string(LightIndex) + "]";
				Shader.SetVec3(Base + ".Position", LightData.Transform.Position);
				Shader.SetVec3(Base + ".Direction", LightData.Transform.GetFrontVector());
				Shader.SetVec3(Base + ".Color", Color);
				Shader.SetFloat(Base + ".Constant", Constant);
				Shader.SetFloat(Base + ".Linear", Linear);
				Shader.SetFloat(Base + ".Quadratic", Quadratic);
				Shader.SetFloat(Base + ".InnerCutoff", InnerCutoff);
				Shader.SetFloat(Base + ".OuterCutoff", OuterCutoff);
				Shader.SetInt(Base + ".LightingType", static_cast<int>(LightingType));
			}

			Shader.SetInt("uLightCount", static_cast<int32_t>(LightCount));
		}
		if (Item.MaterialID != CurrentMaterial)
		{
			CurrentMaterial = Item.MaterialID;
			BindMaterial(Shaders[CurrentShader], Materials[CurrentMaterial]);
		}
		if (Item.MeshID != CurrentMesh)
		{
			CurrentMesh = Item.MeshID;
		}

		Shaders[CurrentShader].SetMat4("uModel", Item.Model);
		Shaders[CurrentShader].SetMat3("uNormalMatrix", glm::mat3(glm::transpose(glm::inverse(Item.Model))));

		Meshes[CurrentMesh].Draw();
	}

	DrawList.clear();
}

void FRenderer::Shutdown()
{
	if (WhiteTexture != 0)
	{
		glDeleteTextures(1, &WhiteTexture);
		WhiteTexture = 0;
	}

	for (const FTexture& Texture : Textures)
	{
		glDeleteTextures(1, &Texture.Id);
	}

	DrawList.clear();
	Shaders.clear();
	Meshes.clear();
	Materials.clear();
	Models.clear();

	Textures.clear();
	Vertices.clear();
	Indices.clear();
}

void FRenderer::UpdateRenderSettings(const FRenderView& InRenderView) const
{
	glViewport(0, 0, InRenderView.WidthScreen, InRenderView.HeightScreen);

	if (InRenderView.RenderSettings.bWireframe)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	glClearColor(
		InRenderView.RenderSettings.BackgroundColor[0],
		InRenderView.RenderSettings.BackgroundColor[1],
		InRenderView.RenderSettings.BackgroundColor[2],
		1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void FRenderer::Submit(
	const uint16_t InShaderID, const uint16_t InMeshID, const uint16_t InMaterialID, const glm::mat4& InModel)
{
	const uint64_t Key = MakeDrawKey(InShaderID, InMaterialID, InMeshID);
	DrawList.emplace_back(Key, InModel, InShaderID, InMaterialID, InMeshID);
}

void FRenderer::BindMaterial(const FShader& InShader, const FMaterial& InMaterial) const
{
	glBindTextureUnit(0, InMaterial.DiffuseMap != 0 ? InMaterial.DiffuseMap : WhiteTexture);
	glBindTextureUnit(1, InMaterial.SpecularMap != 0 ? InMaterial.SpecularMap : WhiteTexture);
	glBindTextureUnit(2, InMaterial.EmissionMap != 0 ? InMaterial.EmissionMap : WhiteTexture);

	InShader.SetVec3("uMaterial.DiffuseColor", InMaterial.DiffuseColor);
	InShader.SetVec3("uMaterial.SpecularColor", InMaterial.SpecularColor);
	InShader.SetVec3("uMaterial.EmissionColor", InMaterial.EmissionColor);
	InShader.SetFloat("uMaterial.Shininess", InMaterial.Shininess);
}

uint16_t FRenderer::CreateModel(std::vector<FModelPart> InModelParts)
{
	FRenderModel Model;
	Model.Parts = std::move(InModelParts);
	Models.emplace_back(std::move(Model));
	return static_cast<uint16_t>(Models.size() - 1);
}

uint16_t FRenderer::CreateShader(const std::string& InVertexPath, const std::string& InFragmentPath)
{
	Shaders.emplace_back(InVertexPath, InFragmentPath);
	return static_cast<uint16_t>(Shaders.size() - 1);
}

uint16_t FRenderer::CreateMaterial(const FMaterial& InMaterial)
{
	Materials.emplace_back(InMaterial);
	return static_cast<uint16_t>(Materials.size() - 1);
}

uint16_t FRenderer::CreateMesh(std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices)
{
	Meshes.emplace_back(std::move(InVertices), std::move(InIndices));
	return static_cast<uint16_t>(Meshes.size() - 1);
}

uint64_t FRenderer::MakeDrawKey(const uint16_t InShaderID, const uint16_t InMaterialID, const uint16_t InMeshID)
{
	constexpr uint32_t ShaderShift = 48U;
	constexpr uint32_t MaterialShift = 32U;
	constexpr uint32_t MeshShift = 16U;

	return static_cast<uint64_t>(InShaderID) << ShaderShift | static_cast<uint64_t>(InMaterialID) << MaterialShift
		| static_cast<uint64_t>(InMeshID) << MeshShift;
}

FTexture& FRenderer::MakeTexture(const char* InPath, const ETextureType InType)
{
	Textures.emplace_back(InPath, FLoadTexture::Load(InPath), InType);
	return Textures.back();
}
