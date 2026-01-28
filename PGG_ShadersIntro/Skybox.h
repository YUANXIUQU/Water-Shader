#pragma once
#include <SDL/SDL.h>
#include "glew.h"
#include "Shader.h"
class Skybox
{
private:
	GLuint cubeVAO;
	GLuint cubeVBO;

	GLuint captureFBO;
	GLuint captureRBO;
	GLuint envMap;

	Shader cubeMapShader;
	Shader hdrSkyShader;
public:
	Skybox();
	GLuint LoadHDRTexture(std::string filename);
	void Draw(glm::mat4 _view, glm::mat4 _proj);
	void renderCube();
};