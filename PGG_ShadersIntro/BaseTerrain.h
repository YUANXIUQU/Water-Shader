#pragma
// This is the main SDL include file
#include <SDL/SDL.h>
#include "GLM/glm.hpp"
#include "glew.h"
#include "Texture.h"
#include "Shader.h"
class BaseTerrain
{
public:
	BaseTerrain();
	~BaseTerrain();

	void Draw(glm::mat4 _view, glm::mat4 _proj, glm::vec4 _plane);

protected:
	GLuint _VAO = 0;
	GLuint _positionVBO = 0;
	GLuint _normalVBO = 0;
	GLuint _uvVBO = 0;
	GLuint _EBO = 0;

	Texture grass;
	Texture rock;
	Texture snow;

	Shader hightmapShader;
	glm::mat4 modelMat;

	unsigned int _numVertices;
	unsigned int indexcount;
};

