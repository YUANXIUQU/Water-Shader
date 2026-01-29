#include "iostream"
#include "stb_image.h"
#include "Texture.h"

void Texture::load(std::string file)
{
	int channels;
	unsigned char* data = stbi_load(file.c_str(), &w, &h, &channels, 0);

	if (!data)
	{
		std::cout << "Failed to load texture: " << file << std::endl;
	}
	GLenum format;
	if (channels == 1)
		format = GL_RED;
	else if (channels == 3)
		format = GL_RGB;
	else if (channels == 4)
		format = GL_RGBA;

	std::cout << file;
	std::cout << channels<<"\n";
	glGenTextures(1, &m_Texid);
	glBindTexture(GL_TEXTURE_2D, m_Texid);

	glTexImage2D(GL_TEXTURE_2D, 0, format,
		w, h, 0,
		format, GL_UNSIGNED_BYTE, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glGenerateMipmap(GL_TEXTURE_2D);

	free(data);
}