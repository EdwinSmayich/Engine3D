#pragma once
#include <glad/gl.h>
#include <iostream>
#include "stb_image.h"

struct FLoadTexture
{
	// TODO: Convert to DSA format
	[[nodiscard]] static uint32_t Load(const char* InPath)
	{
		stbi_set_flip_vertically_on_load(true);

		uint32_t TextureId = 0;
		glGenTextures(1, &TextureId);

		int32_t Width = 0;
		int32_t Height = 0;
		int32_t NrChannels = 0;
		unsigned char* TextureData = stbi_load(InPath, &Width, &Height, &NrChannels, 0);

		if (TextureData)
		{
			int32_t Format = 0;
			if (NrChannels == 1)
			{
				Format = GL_RED;
			}
			else if (NrChannels == 3)
			{
				Format = GL_RGB;
			}
			else if (NrChannels == 4)
			{
				Format = GL_RGBA;
			}

			// Bind texture
			glBindTexture(GL_TEXTURE_2D, TextureId);

			// Upload texture to GPU
			glTexImage2D(GL_TEXTURE_2D, 0, Format, Width, Height, 0, Format, GL_UNSIGNED_BYTE, TextureData);
			glGenerateMipmap(GL_TEXTURE_2D);

			// Texture wrapping mode
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

			// Texture filtering
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			stbi_image_free(TextureData);
		}
		else
		{
			std::cerr << "Texture failed to load at path: " << InPath << "\n";
			stbi_image_free(TextureData);
		}

		return TextureId;
	}
}; // namespace Texture
