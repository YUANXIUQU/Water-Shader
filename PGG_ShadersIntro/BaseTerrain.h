#pragma
// This is the main SDL include file
#include <SDL/SDL.h>
#include "GLM/glm.hpp"
#include "glew.h"
#include "vector"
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
	GLuint _VBO = 0;

	Texture heightMap;
	Texture grass;
	Texture rock;
	Texture snow;

	Shader heightmapShader;

	glm::mat4 modelMat;

	std::vector<float> vertices;
	unsigned rez = 20;
	unsigned int _numVertices;
	unsigned int indexcount;
};

