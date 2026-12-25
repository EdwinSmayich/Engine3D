#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>

/**
 * @brief Shader class for working with OpenGL shaders.
 */
class FShader
{
public:
	/**
     * @brief Constructs a shader program by compiling vertex and fragment shaders from files.
     * Constructor generates the shader on the fly.
     *
     * @param InVertexPath Path to the vertex shader.
     * @param InFragmentPath Path to the fragment shader.
     */
	explicit FShader(const std::string& InVertexPath, const std::string& InFragmentPath);

	/**
     * @brief Destructor for the Shader class.
     * Cleans up OpenGL shader resources when the object is destroyed.
     */
	~FShader();

	/**
     * @brief Deleted copy constructor.
     * Prevents copying of shader objects to avoid resource management issues.
     */
	FShader(const FShader&) = delete;

	/**
     * @brief Deleted assignment operator.
     * Prevents assignment of shader objects to avoid resource management issues.
     */
	FShader& operator=(const FShader&) = delete;

	/**
     * @brief Move constructor.
     */
	FShader(FShader&& InOther) noexcept;

	/**
     * @brief Move assignment.
     */
	FShader& operator=(FShader&& InOther) noexcept;

	/**
     * @brief Activates the shader program.
     */
	void Use() const;

	/**
     * @brief Sets a boolean value for a shader parameter.
     *
     * @param InUniformName Name of the parameter.
     * @param bInValue Value of the parameter.
     */
	void SetBool(const std::string& InUniformName, bool bInValue) const;

	/**
     * @brief Sets an integer value for a shader parameter.
     *
     * @param InUniformName Name of the parameter.
     * @param InValue Value of the parameter.
     */
	void SetInt(const std::string& InUniformName, int32_t InValue) const;

	/**
     * @brief Sets a float value for a shader parameter.
     *
     * @param InUniformName Name of the parameter.
     *
     * @param InValue Value of the parameter.
     */
	void SetFloat(const std::string& InUniformName, float InValue) const;

	/**
     * @brief Sets a vec3 value for a shader uniform.
     *
     * @param InUniformName Name of the uniform variable.
     * @param InValue Value to be assigned.
     */
	void SetVec3(const std::string& InUniformName, const glm::vec3& InValue) const;

	/**
     * @brief Sets a vec4 value for a shader uniform.
     *
     * @param InUniformName Name of the uniform variable.
     * @param InValue Value to be assigned.
     */
	void SetVec4(const std::string& InUniformName, const glm::vec4& InValue) const;

	/**
     * @brief Sets a 3x3 matrix value for a shader uniform.
     *
     * Used mainly for transformation matrices such as
     * Model, View, Projection or MVP matrices.
     *
     * @param InUniformName Name of the uniform variable.
     * @param InValue Matrix to be assigned.
     */
	void SetMat3(const std::string& InUniformName, const glm::mat3& InValue) const;

	/**
     * @brief Sets a 4x4 matrix value for a shader uniform.
     *
     * Used mainly for transformation matrices such as
     * Model, View, Projection or MVP matrices.
     *
     * @param InUniformName Name of the uniform variable.
     * @param InValue Matrix to be assigned.
     */
	void SetMat4(const std::string& InUniformName, const glm::mat4& InValue) const;

	/**
     * @brief Returns the OpenGL shader program ID.
     *
     * @return OpenGL program handle.
     */
	[[nodiscard]] uint32_t GetShaderProgram() const;

private:
	/**
     * @brief Checks shader compilation or program linking errors.
     *
     * @param InShader Shader or program ID.
     * @param InType Type string ("VERTEX", "FRAGMENT", or "PROGRAM").
     */
	static void CheckCompileErrors(uint32_t InShader, const std::string& InType);

	/**
     * @brief Returns cached uniform location.
     */
	[[nodiscard]] int32_t GetUniformLocation(const std::string& InUniformName) const;

	mutable std::unordered_map<std::string, int32_t> UniformLocations;
	uint32_t ID = 0;
};
