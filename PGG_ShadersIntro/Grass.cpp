#include "Grass.h"

Grass::Grass():
	GrassShader("grassVert.txt","grassFrag.txt","grassGeometry.txt","","")
{
	heightMap.load("iceland.png");
	GrassShader.setUniform("tW", (float)heightMap.getW());
	GrassShader.setUniform("tH", (float)heightMap.getH());
	for (float x = -20; x < 20; x += 0.2f)
	{
		for (float z = -20; z<20; z += 0.2f)
		{
			int randNumberX = rand() % 10 + 1;
			int randNumberZ = rand() % 10 + 1;
			positions.push_back(glm::vec3(x + (float)randNumberX / 10.0f, 0, z + (float)randNumberZ / 50.0f));
		}
	}
	srand(time(NULL));
	glGenVertexArrays(1, &_VAO);
	glBindVertexArray(_VAO);

	glGenBuffers(1, &_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, _VBO);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	grassTex.load("grass_texture.png");
	
	windFlow.load("dudvMap.png");
	GrassShader.use();
	glActiveTexture(GL_TEXTURE0);
	GrassShader.setUniform("grassTex", 0);
	glBindTexture(GL_TEXTURE_2D, grassTex.getId());

	glActiveTexture(GL_TEXTURE1);
	GrassShader.setUniform("windMap", 1);
	glBindTexture(GL_TEXTURE_2D, grassTex.getId());
}
Grass::~Grass(){}

void Grass::Draw(glm::mat4 _view, glm::mat4 _proj, glm::vec4 _plane)
{
	GrassShader.use();

	GrassShader.setUniform("tW", (float)heightMap.getW());
	GrassShader.setUniform("tH", (float)heightMap.getH());
	glActiveTexture(GL_TEXTURE0);
	GrassShader.setUniform("grassTex", 0);
	glBindTexture(GL_TEXTURE_2D, grassTex.getId());

	glActiveTexture(GL_TEXTURE1);
	GrassShader.setUniform("windMap", 1);
	glBindTexture(GL_TEXTURE_2D, grassTex.getId());

	glActiveTexture(GL_TEXTURE2);
	GrassShader.setUniform("heightMap", 2);
	glBindTexture(GL_TEXTURE_2D, heightMap.getId());

	GrassShader.setUniform("model", modelMat);
	GrassShader.setUniform("view", _view);
	GrassShader.setUniform("projection", _proj);
	GrassShader.setUniform("plane", _plane);
	float t = SDL_GetTicks();
	GrassShader.setUniform("time", t);

	glBindVertexArray(_VAO);
	glDrawArrays(GL_POINTS, 0, positions.size());
}