#pragma once
#include <SDL/SDL.h>
#include "glew.h"
#include "string"

class Texture
{
private:
	unsigned int m_Texid;
	int w;
	int h;
public:
	void load(std::string file);
	unsigned int getId() { return m_Texid; }
	int getW() { return w; }
	int getH() { return h; }
};
