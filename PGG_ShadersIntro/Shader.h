#pragma once
#include <iostream>
#include <GLM/glm.hpp>
#include <GLM/gtc/matrix_transform.hpp> 
#include <GLM/gtc/type_ptr.hpp> 
#include "glew.h"
#include "string"

class Shader
{
private:
	GLuint _shaderProgram;

	// These are for storing the Uniform locations of shader variables
	// We need these so we can send Uniform data to them
public:
	Shader(const std::string v, const std::string f, const std::string g = "", const std::string tcs = "",
		const std::string tes = "");
	bool CheckShaderCompiled(GLint shader);
	void use();

	void setUniform(std::string uniform, glm::mat4 value);
	void setUniform(std::string uniform, glm::vec2 value);
	void setUniform(std::string uniform, glm::vec3 value);
	void setUniform(std::string uniform, glm::vec4 value);
	void setUniform(std::string uniform, float value);
	void setUniform(std::string uniform, int value);

};