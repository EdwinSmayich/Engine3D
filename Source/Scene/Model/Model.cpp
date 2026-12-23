#include "Model.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <algorithm>
#include <iostream>
#include "Renderer/Texture/LoadTexture.h"

// Our texture slot to the one Assimp queries materials by. Kept file local so
// that aiTextureType stays out of Model.h and the header pulls in no Assimp.
static aiTextureType ToAssimpType(const ETextureType InType)
{
	constexpr uint8_t TypeCount = static_cast<uint8_t>(ETextureType::Count);
	constexpr std::array<aiTextureType, TypeCount> AiTextureTypeNames = {
		aiTextureType_NONE, aiTextureType_DIFFUSE, aiTextureType_SPECULAR, aiTextureType_EMISSIVE
	};

	static_assert(AiTextureTypeNames.size() == TypeCount, "AiTextureTypeNames size mismatch");
	static_assert(AiTextureTypeNames.back() != aiTextureType_NONE, "Missing mapping in AiTextureTypeNames");

	const uint8_t Index = static_cast<uint8_t>(InType);
	if (Index < static_cast<uint8_t>(AiTextureTypeNames.size()))
	{
		return AiTextureTypeNames[Index];
	}

	return aiTextureType_NONE;
}

FModel::FModel(const std::string& InPath)
{
	LoadModel(InPath);
}

void FModel::Draw(const FShader& InShader) const
{
	for (const FMesh& Mesh : Meshes)
	{
		Mesh.Draw(InShader);
	}
}

void FModel::LoadModel(const std::string& InPath)
{
	// The Importer owns the aiScene and frees it when it goes out of scope, so
	// every conversion to our own types has to finish before this returns
	Assimp::Importer Importer;
	const aiScene* Scene =
		Importer.ReadFile(InPath, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);

	// A partly read file still comes back as a non-null scene, so the flag has
	// to be checked explicitly or the model loads silently incomplete
	if (!Scene || (Scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !Scene->mRootNode)
	{
		std::cerr << "ERROR::ASSIMP " << Importer.GetErrorString() << "\n";
		return;
	}

	// The node tree only holds indices, so the scene is the one place that
	// knows how many meshes there are in total
	Meshes.reserve(Scene->mNumMeshes);

	// Materials name their textures relative to the model file
	Directory = InPath.substr(0, InPath.find_last_of("/\\"));

	ProcessNode(Scene->mRootNode, Scene);
}

void FModel::ProcessNode(const aiNode* InNode, const aiScene* InScene)
{
	// A node stores indices into the scene's flat mesh array rather than meshes
	// of its own, because several nodes may point at the same geometry
	for (uint32_t Index = 0; Index < InNode->mNumMeshes; ++Index)
	{
		const aiMesh* Mesh = InScene->mMeshes[InNode->mMeshes[Index]];
		Meshes.push_back(ProcessMesh(Mesh, InScene));
	}

	// The tree has no fixed depth, so each child is handled the same way
	for (uint32_t Index = 0; Index < InNode->mNumChildren; ++Index)
	{
		ProcessNode(InNode->mChildren[Index], InScene);
	}
}

FMesh FModel::ProcessMesh(const aiMesh* InMesh, const aiScene* InScene)
{
	std::vector<FVertex> Vertices;
	std::vector<GLuint> Indices;
	std::vector<FTexture> Textures;

	// Both sizes are known up front, so allocate once instead of growing
	Vertices.reserve(InMesh->mNumVertices);
	Indices.reserve(static_cast<size_t>(InMesh->mNumFaces) * 3); // Triangulate guarantees three per face

	for (GLuint Index = 0; Index < InMesh->mNumVertices; ++Index)
	{
		FVertex Vertex;

		// Assimp has its own vector type, so each field is copied across by hand
		Vertex.Position.x = InMesh->mVertices[Index].x;
		Vertex.Position.y = InMesh->mVertices[Index].y;
		Vertex.Position.z = InMesh->mVertices[Index].z;

		if (InMesh->HasNormals())
		{
			Vertex.Normal.x = InMesh->mNormals[Index].x;
			Vertex.Normal.y = InMesh->mNormals[Index].y;
			Vertex.Normal.z = InMesh->mNormals[Index].z;
		}

		// A mesh carries up to eight sets of texture coordinates and may carry
		// none at all, so the first set has to be checked before it is read
		if (InMesh->mTextureCoords[0])
		{
			Vertex.TexCoords.x = InMesh->mTextureCoords[0][Index].x;
			Vertex.TexCoords.y = InMesh->mTextureCoords[0][Index].y;
		}
		else
		{
			Vertex.TexCoords = glm::vec2(0.0f);
		}

		Vertices.push_back(Vertex);
	}

	for (uint32_t I = 0; I < InMesh->mNumFaces; ++I)
	{
		const aiFace& Face = InMesh->mFaces[I];
		for (uint32_t J = 0; J < Face.mNumIndices; ++J)
		{
			Indices.push_back(Face.mIndices[J]);
		}
	}

	// Materials live in their own flat array and meshes reference them by index,
	// the same way nodes reference meshes
	if (InMesh->mMaterialIndex < InScene->mNumMaterials)
	{
		const aiMaterial* Material = InScene->mMaterials[InMesh->mMaterialIndex];

		std::vector<FTexture> DiffuseMap = LoadMaterialTextures(Material, ETextureType::Diffuse);
		Textures.insert(Textures.end(), DiffuseMap.begin(), DiffuseMap.end());

		std::vector<FTexture> SpecularMap = LoadMaterialTextures(Material, ETextureType::Specular);
		Textures.insert(Textures.end(), SpecularMap.begin(), SpecularMap.end());
	}

	// The Mesh constructor takes its vectors by value so that it can claim them,
	// which only pays off if they are handed over rather than passed as lvalues
	return FMesh(std::move(Vertices), std::move(Indices), std::move(Textures));
}

std::vector<FTexture> FModel::LoadMaterialTextures(const aiMaterial* InMaterial, ETextureType InType)
{
	std::vector<FTexture> Result;
	const aiTextureType AiType = ToAssimpType(InType);
	const uint32_t Count = InMaterial->GetTextureCount(AiType);

	// Draw() binds one uniform per type, so anything past the first is dropped.
	// Say so rather than letting the limit go unnoticed
	if (Count > 1)
	{
		std::cerr << "Our design keeps one texture per type " << Directory << "\n";
	}

	for (uint32_t Index = 0; Index < Count; ++Index)
	{
		aiString Str;
		InMaterial->GetTexture(AiType, Index, &Str);
		std::string FullPath = Directory + "/" + Str.C_Str();

		// Meshes of one model usually share their textures. A linear scan is
		// enough here: there are tens of them and this runs once, at load
		// clang-format off
        const auto It = std::ranges::find_if(LoadedTextures, [&](const FTexture& InTexture)
        {
            return InTexture.Path == FullPath;
        });
		// clang-format on

		if (It != LoadedTextures.end())
		{
			Result.push_back(*It);
		}
		else
		{
			FTexture Tex;
			Tex.Id = FLoadTexture::Load(FullPath.c_str());
			Tex.Type = InType;
			Tex.Path = FullPath;

			LoadedTextures.push_back(Tex);
			Result.push_back(Tex);
		}
	}

	return Result;
}
