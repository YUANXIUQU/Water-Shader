#pragma once
#include "Texture.h"
#include "Shader.h"
#include <vector>

class Grass
{
public:
	Grass();
	~Grass();

	void Draw(glm::mat4 _view, glm::mat4 _proj, glm::vec4 _plane);
protected:
	GLuint _VAO = 0;
	GLuint _VBO = 0;

	Texture heightMap;
	Texture grassTex;
	Texture windFlow;
	Shader GrassShader;

	glm::mat4 modelMat=glm::mat4(1);
	std::vector<glm::vec3> positions;

};