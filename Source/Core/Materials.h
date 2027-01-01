#pragma once
#include <glm/vec3.hpp>
#include <ranges>
#include <unordered_map>
#include <vector>
#include <string>

enum class ETextureType : uint8_t
{
	None,
	Diffuse,
	Specular,
	Emission,

	Count
};

struct FTexture
{
	std::string Path;
	uint32_t Id = 0;
	ETextureType Type = ETextureType::None;
};

struct FMaterial
{
	uint32_t DiffuseMap = 0;
	uint32_t SpecularMap = 0;
	uint32_t EmissionMap = 0;

	glm::vec3 DiffuseColor{ 1.0f };
	glm::vec3 SpecularColor{ 1.0f };
	glm::vec3 EmissionColor{ 0.0f };
	float Shininess = 32.0f;
};

struct FColorPreset
{
	glm::vec3 Ambient{ 1.0f };
	glm::vec3 Diffuse{ 1.0f };
	glm::vec3 Specular{ 1.0f };
	float Shininess = 32.0f;
};

struct FMaterialLibrary
{
	// clang-format off
    FMaterialLibrary()
    : MaterialsMap{      // Ambient                         // Diffuse                        // Specular                             // Shininess
        {"Emerald",      {{0.0215f, 0.1745f, 0.0215f},      {0.07568f, 0.61424f, 0.07568f},   {0.633f, 0.727811f, 0.633f},            0.6f * 128.0f}},
        {"Jade",         {{0.135f, 0.2225f, 0.1575f},       {0.54f, 0.89f, 0.63f},            {0.316228f, 0.316228f, 0.316228f},      0.1f * 128.0f}},
        {"Obsidian",     {{0.05375f, 0.05f, 0.06625f},      {0.18275f, 0.17f, 0.22525f},      {0.332741f, 0.328634f, 0.346435f},      0.3f * 128.0f}},
        {"Pearl",        {{0.25f, 0.20725f, 0.20725f},      {1.0f, 0.829f, 0.829f},           {0.296648f, 0.296648f, 0.296648f},      0.088f * 128.0f}},
        {"Ruby",         {{0.1745f, 0.01175f, 0.01175f},    {0.61424f, 0.04136f, 0.04136f},   {0.727811f, 0.626959f, 0.626959f},      0.6f * 128.0f}},
        {"Turquoise",    {{0.1f, 0.18725f, 0.1745f},        {0.396f, 0.74151f, 0.69102f},     {0.297254f, 0.30829f, 0.306678f},       0.1f * 128.0f}},
             
        {"Brass",        {{0.329412f, 0.223529f, 0.027451f},{0.780392f, 0.568627f, 0.113725f},{0.992157f, 0.941176f, 0.807843f},      0.21794872f * 128.0f}},
        {"Bronze",       {{0.2125f, 0.1275f, 0.054f},       {0.714f, 0.4284f, 0.18144f},      {0.393548f, 0.271906f, 0.166721f},      0.2f * 128.0f}},
        {"Chrome",       {{0.25f, 0.25f, 0.25f},            {0.4f, 0.4f, 0.4f},               {0.774597f, 0.774597f, 0.774597f},      0.6f * 128.0f}},
        {"Copper",       {{0.19125f, 0.0735f, 0.0225f},     {0.7038f, 0.27048f, 0.0828f},     {0.256777f, 0.137622f, 0.086014f},      0.1f * 128.0f}},
        {"Gold",         {{0.24725f, 0.1995f, 0.0745f},     {0.75164f, 0.60648f, 0.22648f},   {0.628281f, 0.555802f, 0.366065f},      0.4f * 128.0f}},
        {"Silver",       {{0.19225f, 0.19225f, 0.19225f},   {0.50754f, 0.50754f, 0.50754f},   {0.508273f, 0.508273f, 0.508273f},      0.4f * 128.0f}},
        
        {"BlackPlastic", {{0.0f, 0.0f, 0.0f},               {0.01f, 0.01f, 0.01f},            {0.50f, 0.50f, 0.50f},                  0.25f * 128.0f}},
        {"CyanPlastic",  {{0.0f, 0.1f, 0.06f},              {0.0f, 0.50980492f, 0.50980392f}, {0.50196078f, 0.50196078f, 0.50196078f},0.25f * 128.0f}},
        {"GreenPlastic", {{0.0f, 0.0f, 0.0f},               {0.1f, 0.35f, 0.1f},              {0.45f, 0.55f, 0.45f},                  0.25f * 128.0f}},
        {"RedPlastic",   {{0.0f, 0.0f, 0.0f},               {0.5f, 0.0f, 0.0f},               {0.7f, 0.6f, 0.6f},                     0.25f * 128.0f}},
        {"WhitePlastic", {{0.0f, 0.0f, 0.0f},               {0.55f, 0.55f, 0.55f},            {0.70f, 0.70f, 0.70f},                  0.25f * 128.0f}},
        {"YellowPlastic",{{0.0f, 0.0f, 0.0f},               {0.5f, 0.5f, 0.0f},               {0.60f, 0.60f, 0.50f},                  0.25f * 128.0f}},
             
        {"BlackRubber",  {{0.02f, 0.02f, 0.02f},            {0.01f, 0.01f, 0.01f},            {0.4f, 0.4f, 0.4f},                     0.078125f * 128.0f}},
        {"CyanRubber",   {{0.0f, 0.05f, 0.05f},             {0.4f, 0.5f, 0.5f},               {0.04f, 0.7f, 0.7f},                    0.078125f * 128.0f}},
        {"GreenRubber",  {{0.0f, 0.05f, 0.0f},              {0.4f, 0.5f, 0.4f},               {0.04f, 0.7f, 0.04f},                   0.078125f * 128.0f}},
        {"RedRubber",    {{0.05f, 0.0f, 0.0f},              {0.5f, 0.4f, 0.4f},               {0.7f, 0.04f, 0.04f},                   0.078125f * 128.0f}},
        {"WhiteRubber",  {{0.05f, 0.05f, 0.05f},            {0.5f, 0.5f, 0.5f},               {0.7f, 0.7f, 0.7f},                     0.078125f * 128.0f}},
        {"YellowRubber", {{0.05f, 0.05f, 0.0f},             {0.5f, 0.5f, 0.4f},               {0.7f, 0.7f, 0.04f},                    0.078125f * 128.0f}}
    } {}
	// clang-format on

	FMaterialLibrary(const FMaterial&) = delete;
	FMaterialLibrary& operator=(const FMaterial&&) = delete;

	[[nodiscard]] FMaterial MakeMaterial(const FColorPreset& InColorPreset)
	{
		FMaterial Material;
		Material.DiffuseColor = InColorPreset.Diffuse;
		Material.SpecularColor = InColorPreset.Specular;
		//Material.EmissionColor = InColorPreset.;
		Material.Shininess = InColorPreset.Shininess;
		return Material;
	}

	[[nodiscard]] const FColorPreset& Get(const std::string& InName) const
	{
		return MaterialsMap.at(InName);
	}

	[[nodiscard]] std::vector<std::string> GetMaterialsNames() const
	{
		std::vector<std::string> Names;

		Names.reserve(MaterialsMap.size());
		for (const auto& ItemKey : MaterialsMap | std::views::keys)
		{
			Names.push_back(ItemKey);
		}

		return Names;
	}

private:
	std::unordered_map<std::string, FColorPreset> MaterialsMap;
};
