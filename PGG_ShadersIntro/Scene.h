
#include "Water.h"
// The GLM library contains vector and matrix functions and classes for us to use
// They are designed to easily work with OpenGL!
#include <GLM/glm.hpp> // This is the main GLM header
#include <GLM/gtc/matrix_transform.hpp> // This one lets us use matrix transformations
#include <GLM/gtc/type_ptr.hpp> // This one gives us access to a utility function which makes sending data to OpenGL nice and easy
#include "Shader.h"
#include "Skybox.h"
#include "BaseTerrain.h"
#include "Grass.h"
#include "Camera.h"


class Scene
{
public:

	Scene();
	~Scene();

	void ChangeCameraAngleX(float value) { _cameraAngleX += value; }
	void ChangeCameraAngleY(float value) { _cameraAngleY += value; }
	void ChangeMouseMotionX(float x) { _mouseDX += x; }
	void ChangeMouseMotionY(float y) { _mouseDY += y; }

	void Update(float deltaTs);


	void Draw();


	// Getters and Setters for various scene object variables
	// These are very specific to the scene, your design should move them out of here

	void SetAnimateLight(bool value) { _animateLight = value; }
	bool GetAnimateLight() { return _animateLight; }

	void SetAnimateCube(bool value) { _animateCentreCube = value; }
	bool GetAnimateCube() { return _animateCentreCube; }

	void SetCubeAngle(float value) { _cube1Angle = value; }
	float GetCubeAngle() { return _cube1Angle; }
	void initializeFBO()
	{
		glGenFramebuffers(1, &ReflectionFrameBuffer);
		glBindFramebuffer(GL_FRAMEBUFFER, ReflectionFrameBuffer);
		glGenTextures(1, &reflectionTexture);
		glBindTexture(GL_TEXTURE_2D, reflectionTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, reflectionTexture, 0);
		glGenRenderbuffers(1, &reflectionDepthBuffer);
		glBindRenderbuffer(GL_RENDERBUFFER, reflectionDepthBuffer);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, 256, 256);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, reflectionDepthBuffer);


		glGenFramebuffers(1, &RefractionFrameBuffer);
		glBindFramebuffer(GL_FRAMEBUFFER, RefractionFrameBuffer);
		glGenTextures(1, &refractionTexture);
		glBindTexture(GL_TEXTURE_2D, refractionTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, refractionTexture, 0);

		// Depth Texture
		glGenTextures(1, &refractionDepthBuffer);
		glBindTexture(GL_TEXTURE_2D, refractionDepthBuffer);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, 256, 256, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, refractionDepthBuffer, 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	unsigned int getReflectionTex()
	{
		return reflectionTexture;
	}

	unsigned int getRefractionTex()
	{
		return refractionTexture;
	}

	unsigned int getRefractionDepthTex()
	{
		return refractionDepthBuffer;
	}

	void bindReflectionbuffer()
	{
		glViewport(0, 0, 256, 256);
		glBindFramebuffer(GL_FRAMEBUFFER, ReflectionFrameBuffer);
	}

	void bindRefractionbuffer()
	{
		glViewport(0, 0, 256, 256);
		glBindFramebuffer(GL_FRAMEBUFFER, RefractionFrameBuffer);
	}

	void unbindReflectionbuffer()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, 1000, 700);
	}

	void unbindRefractionbuffer()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, 1000, 700);
	}

protected:

	Camera cam;
	Water waterModel;
	BaseTerrain Canyon;
	Grass grass;
	Skybox SunSky;

	Shader waterShader;
	//Framebuffer
	unsigned int ReflectionFrameBuffer;
	unsigned int reflectionTexture;
	unsigned int reflectionDepthBuffer;

	unsigned int RefractionFrameBuffer;
	unsigned int refractionTexture;
	unsigned int refractionDepthBuffer;



	// Model matrices for three cubes
	glm::mat4 _modelWater;
	glm::mat4 _modelTerrain;

	glm::mat4 _viewMatrix;
	glm::mat4 _projMatrix;

	float _mouseDX = 0;
	float _mouseDY = 0;

	// Angle of rotation for our cube
	float _cube1Angle;
	float _cameraAngleX, _cameraAngleY;


	// Bools for turning animations on and off 
	bool _animateCentreCube, _animateLight;

};
