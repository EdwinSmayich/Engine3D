#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include "glm/gtc/type_ptr.hpp"
#include <glad/gl.h>

FShader::FShader(const std::string& InVertexPath, const std::string& InFragmentPath)
{
	// 1. Retrieve the vertex/fragment source code from FilePath
	const std::ifstream VertexShaderFile(InVertexPath);
	const std::ifstream FragmentShaderFile(InFragmentPath);

	// Open files
	if (!VertexShaderFile.is_open() || !FragmentShaderFile.is_open())
	{
		std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << InVertexPath << " or " << InFragmentPath << '\n';
		return;
	}

	std::stringstream VertexStream;
	std::stringstream FragmentStream;

	// Read file's buffer contents into streams
	VertexStream << VertexShaderFile.rdbuf();
	FragmentStream << FragmentShaderFile.rdbuf();

	// Convert stream into string
	const std::string VertexCode = VertexStream.str();
	const std::string FragmentCode = FragmentStream.str();

	const char* VertexShaderCode = VertexCode.c_str();
	const char* FragmentShaderCode = FragmentCode.c_str();

	// 2. compile shaders
	// Vertex shader
	uint32_t Vertex = 0;
	Vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(Vertex, 1, &VertexShaderCode, nullptr);
	glCompileShader(Vertex);
	CheckCompileErrors(Vertex, "VERTEX");

	// Fragment shader
	uint32_t Fragment = 0;
	Fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(Fragment, 1, &FragmentShaderCode, nullptr);
	glCompileShader(Fragment);
	CheckCompileErrors(Fragment, "FRAGMENT");

	// Shader program
	ID = glCreateProgram();
	glAttachShader(ID, Vertex);
	glAttachShader(ID, Fragment);
	glLinkProgram(ID);
	CheckCompileErrors(ID, "PROGRAM");

	glDeleteShader(Vertex);
	glDeleteShader(Fragment);
}

FShader::~FShader()
{
	if (ID != 0)
	{
		glDeleteProgram(ID);
	}
}

FShader::FShader(FShader&& InOther) noexcept
	: UniformLocations(std::move(InOther.UniformLocations))
	, ID(InOther.ID)
{
	InOther.ID = 0;
}

FShader& FShader::operator=(FShader&& InOther) noexcept
{
	if (this != &InOther)
	{
		if (ID != 0)
		{
			glDeleteProgram(1, &ID);
		}

		ID = InOther.ID;
		UniformLocations = std::move(InOther.UniformLocations);

		InOther.ID = 0;
	}

	return *this;
}

void FShader::Use() const
{
	glUseProgram(ID);
}

void FShader::SetBool(const std::string& InUniformName, bool bInValue) const
{
	glUniform1i(GetUniformLocation(InUniformName), static_cast<int>(bInValue));
}

void FShader::SetInt(const std::string& InUniformName, int32_t InValue) const
{
	glUniform1i(GetUniformLocation(InUniformName), InValue);
}

void FShader::SetFloat(const std::string& InUniformName, float InValue) const
{
	glUniform1f(GetUniformLocation(InUniformName), InValue);
}

void FShader::SetVec3(const std::string& InUniformName, const glm::vec3& InValue) const
{
	glUniform3fv(GetUniformLocation(InUniformName), 1, glm::value_ptr(InValue));
}

void FShader::SetVec4(const std::string& InUniformName, const glm::vec4& InValue) const
{
	glUniform4fv(GetUniformLocation(InUniformName), 1, glm::value_ptr(InValue));
}

void FShader::SetMat3(const std::string& InUniformName, const glm::mat3& InValue) const
{
	glUniformMatrix3fv(GetUniformLocation(InUniformName), 1, GL_FALSE, glm::value_ptr(InValue));
}

void FShader::SetMat4(const std::string& InUniformName, const glm::mat4& InValue) const
{
	glUniformMatrix4fv(GetUniformLocation(InUniformName), 1, GL_FALSE, glm::value_ptr(InValue));
}

GLuint FShader::GetShaderProgram() const
{
	return ID;
}

void FShader::CheckCompileErrors(const uint32_t InShader, const std::string& InType)
{
	int32_t Success = 0;

	if (InType != "PROGRAM")
	{
		glGetShaderiv(InShader, GL_COMPILE_STATUS, &Success);

		if (!Success)
		{
			int32_t InfoLogLength = 0;
			glGetShaderiv(InShader, GL_INFO_LOG_LENGTH, &InfoLogLength);

			std::string InfoLog(static_cast<size_t>(InfoLogLength), '\0');
			glGetShaderInfoLog(InShader, InfoLogLength, nullptr, InfoLog.data());

			std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << InType << '\n' << InfoLog << '\n';
		}
	}
	else
	{
		glGetProgramiv(InShader, GL_LINK_STATUS, &Success);

		if (!Success)
		{
			int32_t InfoLogLength = 0;
			glGetProgramiv(InShader, GL_INFO_LOG_LENGTH, &InfoLogLength);

			std::string InfoLog(static_cast<std::size_t>(InfoLogLength), '\0');
			glGetProgramInfoLog(InShader, InfoLogLength, nullptr, InfoLog.data());

			std::cerr << "ERROR::PROGRAM_LINKING_ERROR of type: " << InType << "\n" << InfoLog << '\n';
		}
	}
}

int32_t FShader::GetUniformLocation(const std::string& InUniformName) const
{
	const auto It = UniformLocations.find(InUniformName);
	if (It != UniformLocations.end())
	{
		return It->second;
	}

	const int32_t Location = glGetUniformLocation(ID, InUniformName.c_str());
	UniformLocations.emplace(InUniformName, Location);

	return Location;
}
