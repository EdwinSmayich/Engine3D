#include "Renderer.h"

#include "Core/Application.h"
#include "Core/Materials.h"
#include "Shader/Shader.h"
#include "Texture/LoadTexture.h"
#include <algorithm>

constexpr uint32_t Max_Lights = 16;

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
	Textures = { MakeTexture(TEXTURE_DIR "Container2.png", ETextureType::Diffuse),
				 MakeTexture(TEXTURE_DIR "Container2_Specular.png", ETextureType::Specular),
				 MakeTexture(TEXTURE_DIR "Matrix.jpg", ETextureType::Emission) };

	LitShaderID = CreateShader(SHADER_DIR "4.6.Shader.vert", SHADER_DIR "4.6.Shader.frag");
	if (LitShaderID == InvalidID)
	{
		Shutdown();
		return false;
	}
	EmeraldMaterialID = CreateMaterial("Emerald");
	if (EmeraldMaterialID == InvalidID)
	{
		Shutdown();
		return false;
	}
	CubeMeshID = CreateMesh(Vertices, Indices, Textures);
	if (CubeMeshID == InvalidID)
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

void FRenderer::Submit(
	const uint16_t InShaderID, const uint16_t InMaterialID, const uint16_t InMeshID, const glm::mat4& InModel)
{
	const uint64_t Key = MakeDrawKey(InShaderID, InMaterialID, InMeshID);
	DrawList.emplace_back(Key, InModel, InShaderID, InMaterialID, InMeshID);
}

void FRenderer::RenderFrame(const FRenderView& InRenderView)
{
	std::ranges::sort(
		DrawList, [](const FDrawItem& InItemA, const FDrawItem& InItemB) { return InItemA.Key < InItemB.Key; });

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

	uint16_t CurrentShader = UINT16_MAX;
	uint16_t CurrentMaterial = UINT16_MAX;
	uint16_t CurrentMesh = UINT16_MAX;

	auto& [Lights, Projection, View, ViewPosition, RenderSettings] = InRenderView;
	uint32_t LightCount = static_cast<uint32_t>(Lights.size());
	LightCount = glm::min(LightCount, Max_Lights);

	for (const auto& Item : DrawList)
	{
		if (Item.ShaderID != CurrentShader)
		{
			CurrentShader = Item.ShaderID;
			CurrentMaterial = UINT16_MAX;
			CurrentMesh = UINT16_MAX;

			FShader& Shader = Shaders[CurrentShader];

			Shader.Use();
			Shader.SetMat4("uProjection", Projection);
			Shader.SetMat4("uView", View);
			Shader.SetVec3("uViewPos", ViewPosition);
			Shader.SetFloat("uAmbientStrength", RenderSettings.AmbientStrength);

			for (uint32_t LightIndex = 0; LightIndex < LightCount; ++LightIndex)
			{
				const auto& [Transform, Color, Constant, Linear, Quadratic, InnerCutoff, OuterCutoff, Type, LightingType] =
					Lights[LightIndex];

				const std::string Base = "uLights[" + std::to_string(LightIndex) + "]";
				Shader.SetVec3(Base + ".Position", Transform.Position);
				Shader.SetVec3(Base + ".Direction", Transform.GetFrontVector());
				Shader.SetVec3(Base + ".Color", Color);
				Shader.SetFloat(Base + ".Constant", Constant);
				Shader.SetFloat(Base + ".Linear", Linear);
				Shader.SetFloat(Base + ".Quadratic", Quadratic);
				Shader.SetFloat(Base + ".InnerCutoff", InnerCutoff);
				Shader.SetFloat(Base + ".OuterCutoff", OuterCutoff);
				Shader.SetInt(Base + ".LightingType", static_cast<int>(LightingType));
			}

			Shader.SetInt("uLightCount", LightCount);
		}

		if (Item.MaterialID != CurrentMaterial)
		{
			CurrentMaterial = Item.MaterialID;
			FShader& Shader = Shaders[CurrentShader];
			const auto& [Diffuse, Specular, Emission, Shininess] = Materials[CurrentMaterial];

			Shader.SetVec3("uMaterial.Diffuse", Diffuse);
			Shader.SetVec3("uMaterial.Specular", Specular);
			Shader.SetVec3("uMaterial.Emission", Emission);
			Shader.SetFloat("uMaterial.Shininess", Shininess);
		}
		if (Item.MeshID != CurrentMesh)
		{
			CurrentMesh = Item.MeshID;
		}

		Shaders[CurrentShader].SetMat4("uModel", Item.Model);
		Shaders[CurrentShader].SetMat3("uNormalMatrix", glm::mat3(glm::transpose(glm::inverse(Item.Model))));

		Meshes[CurrentMesh].Draw(Shaders[CurrentShader]);
	}

	DrawList.clear();
}

void FRenderer::Shutdown()
{
	for (const FTexture& Texture : Textures)
	{
		glDeleteTextures(1, &Texture.Id);
	}

	DrawList.clear();
	Shaders.clear();
	Meshes.clear();
	Materials.clear();

	Textures.clear();
	Vertices.clear();
	Indices.clear();
}

uint16_t FRenderer::CreateShader(const std::string& InVertexPath, const std::string& InFragmentPath)
{
	Shaders.emplace_back(InVertexPath, InFragmentPath);
	return static_cast<uint16_t>(Shaders.size() - 1);
}

uint16_t FRenderer::CreateMaterial(const std::string& InName)
{
	Materials.emplace_back(MaterialLibrary.Get(InName));
	return static_cast<uint16_t>(Materials.size() - 1);
}

uint16_t FRenderer::CreateMesh(
	std::vector<FVertex> InVertices, std::vector<uint32_t> InIndices, std::vector<FTexture> InTextures)
{
	Meshes.emplace_back(std::move(InVertices), std::move(InIndices), std::move(InTextures));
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

FTexture FRenderer::MakeTexture(const char* InPath, const ETextureType InType)
{
	return FTexture{ InPath, FLoadTexture::Load(InPath), InType };
}
