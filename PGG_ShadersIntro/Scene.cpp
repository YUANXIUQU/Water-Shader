#include <iostream>
#include <fstream>
#include <string>
#include "Scene.h"

Scene::Scene() :
	waterShader("vertShader.txt", "fragShader.txt")
{
	_cube1Angle = 0.0f;
	_cameraAngleX = 0.0f, _cameraAngleY = 0.0f;

	_animateCentreCube = true;
	_animateLight = true;



	//_modelWater;
	_modelWater = glm::scale(glm::mat4(1.0f), glm::vec3(300));
	_modelTerrain = glm::mat4(1.0f);
	_modelTerrain = glm::translate(_modelTerrain, glm::vec3(0, -20, 0));
	// Set up the viewing matrix
	// This represents the camera's orientation and position
	_viewMatrix = cam.GetViewMatrix();

	SunSky.LoadHDRTexture("Sunset.hdr");
	// Set up a projection matrix
	_projMatrix = glm::perspective(45.0f, 1.0f, 0.1f, 1000.0f);
	initializeFBO();
	//SDL_SetRelativeMouseMode(SDL_TRUE);
}

Scene::~Scene()
{
}

void Scene::Update(float deltaTs)
{
	//camera setting
	const Uint8* keys = SDL_GetKeyboardState(nullptr);
	if (keys[SDL_SCANCODE_W])
	{
		cam.MoveForward(deltaTs);
	}
	if (keys[SDL_SCANCODE_S])
	{
		cam.MoveBackward(deltaTs);
	}
	if (keys[SDL_SCANCODE_A])
	{
		cam.MoveLeft(deltaTs);
	}
	if (keys[SDL_SCANCODE_D])
	{
		cam.MoveRight(deltaTs);
	}

	// Mouse motion event
	cam.AddYaw(_mouseDX * 0.1);
	cam.AddPitch(_mouseDY * -0.1);
	_mouseDX = 0.0f;
	_mouseDY = 0.0f;

	waterShader.use();
	waterModel.movefactor += waterModel.waveSpeed * deltaTs;
	if (waterModel.movefactor >= 1.0f)
	{
		waterModel.movefactor -= 1.0f;
	}
	waterShader.setUniform("moveFactor", waterModel.movefactor);
	_viewMatrix = cam.GetViewMatrix();


}

void Scene::Draw()
{
	//Reflection texture////////////////////////////
	bindReflectionbuffer();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	float dis = 2 * (cam.GetPosition().y - 0);
	cam.Position.y -= dis;
	cam.invertPitch();
	glEnable(GL_CLIP_DISTANCE0);
	float offset = 0.1;
	Canyon.Draw(cam.GetViewMatrix(), _projMatrix, glm::vec4(0, 1, 0, 0 + offset));
	SunSky.Draw(cam.GetViewMatrix(), _projMatrix);

	cam.Position.y += dis;
	cam.invertPitch();
	unbindReflectionbuffer();


	//Refraction texture////////////////////////////
	bindRefractionbuffer();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CLIP_DISTANCE0);
	Canyon.Draw(cam.GetViewMatrix(), _projMatrix, glm::vec4(0, -1, 0, 0 + offset));
	grass.Draw(cam.GetViewMatrix(), _projMatrix, glm::vec4(0, -1, 0, 0 + offset));
	SunSky.Draw(cam.GetViewMatrix(), _projMatrix);
	unbindRefractionbuffer();

	//current buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glDisable(GL_CLIP_DISTANCE0);
	SunSky.Draw(cam.GetViewMatrix(), _projMatrix);
	Canyon.Draw(cam.GetViewMatrix(), _projMatrix, glm::vec4(0, -1, 0, 15000));
	grass.Draw(cam.GetViewMatrix(), _projMatrix, glm::vec4(0, -1, 0, 15000));

	waterShader.use();
	glActiveTexture(GL_TEXTURE0);
	waterShader.setUniform("reflectionTex", 0);
	glBindTexture(GL_TEXTURE_2D, getReflectionTex());

	glActiveTexture(GL_TEXTURE1);
	waterShader.setUniform("refractionTex", 1);
	glBindTexture(GL_TEXTURE_2D, getRefractionTex());

	glActiveTexture(GL_TEXTURE2);
	waterShader.setUniform("dudvMap", 2);
	glBindTexture(GL_TEXTURE_2D, waterModel.dudvMap.getId());

	glActiveTexture(GL_TEXTURE3);
	waterShader.setUniform("normalMap", 3);
	glBindTexture(GL_TEXTURE_2D, waterModel.normalMap.getId());

	glActiveTexture(GL_TEXTURE4);
	waterShader.setUniform("depthMap", 4);
	glBindTexture(GL_TEXTURE_2D, getRefractionDepthTex());


	waterShader.setUniform("lightColor", glm::vec3(1, 1, 1));
	waterShader.setUniform("lightPosition", glm::vec3(0, 20, 0));
	waterShader.setUniform("modelMat", _modelWater);
	waterShader.setUniform("projMat", _projMatrix);
	waterShader.setUniform("viewMat", cam.GetViewMatrix());
	waterShader.setUniform("cameraPos", cam.GetPosition());
	waterShader.setUniform("plane", glm::vec4(0, -1, 0, 15000));

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//glDepthMask(GL_FALSE);
	waterModel.Draw();
	//glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glUseProgram(0);
}
