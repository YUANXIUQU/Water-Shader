
#pragma
// This is the main SDL include file
#include <SDL/SDL.h>
#include "glew.h"
#include "Texture.h"

class Water
{
public:
	Water();
	~Water();

	void Draw();
	Texture dudvMap;
	Texture normalMap;
	float movefactor = 0;
	float waveSpeed = 0.05;
protected:
	GLuint _VAO;
	unsigned int _numVertices;

};

