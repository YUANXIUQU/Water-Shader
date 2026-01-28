
// This is the main SDL include file
#include <SDL/SDL.h>

// I have added glew.h, wglew.h and glew.c to my VS project
// I find this the easiest way to include it
// To compile and link GLEW like this ('statically') you must add  GLEW_STATIC  into Configuration Properties -> C/C++ -> Preprocessor -> Preprocessor Definitions
#include "glew.h"
#include "Scene.h"

// GUI system: https://github.com/ocornut/imgui
// - prevent compile error by building with: WINDOWS_IGNORE_PACKING_MISMATCH
#include <imgui.h>
#include <imgui_impl_sdl.h>
#include <imgui_impl_opengl3.h>
#include "Camera.h"

// iostream is so we can output error messages to console
#include <iostream>
#include <string>

// An initialisation function, mainly for GLEW
// This will also print to console the version of OpenGL we are using
bool InitGL()
{
	// GLEW has a problem with loading core OpenGL
	// See here: https://www.opengl.org/wiki/OpenGL_Loading_Library
	// The temporary workaround is to enable its 'experimental' features
	glewExperimental = GL_TRUE;

	GLenum err = glewInit();
	if (GLEW_OK != err)
	{
		/* Problem: glewInit failed, something is seriously wrong. */
		std::cerr << "Error: GLEW failed to initialise with message: " << glewGetErrorString(err) << std::endl;
		return false;
	}
	std::cout << "INFO: Using GLEW " << glewGetString(GLEW_VERSION) << std::endl;

	std::cout << "INFO: OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;
	std::cout << "INFO: OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << "INFO: OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "INFO: OpenGL Shading Language Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

	return true;
}


int main(int argc, char* argv[])
{
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		// Something went very wrong in initialisation, all we can do is exit
		std::cout << "Whoops! Something went very wrong, cannot initialise SDL :(" << std::endl;
		return -1;
	}



	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);


	int winPosX = 100;
	int winPosY = 100;
	int winWidth = 1000;
	int winHeight = 700;
	SDL_Window* window = SDL_CreateWindow("My Renderer",  // The first parameter is the window title
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		winWidth, winHeight,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);

	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

	SDL_GLContext glcontext = SDL_GL_CreateContext(window);

	if (!InitGL())
	{
		return -1;
	}



	// Setting up the GUI system
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	ImGui::StyleColorsDark();

	const char* glslVersion = "#version 430 core";
	ImGui_ImplSDL2_InitForOpenGL(window, glcontext);
	ImGui_ImplOpenGL3_Init(glslVersion);

	bool showLightingWindow = true;


	// This function returns the number of milliseconds since SDL was initialised
	unsigned int lastTime = SDL_GetTicks();


	// Enable the depth test to make sure triangles in front are always in front no matter the order they are drawn
	// When you do this, don't forget to clear the depth buffer at the start of each frame - otherwise you just get an empty screen!
	glEnable(GL_DEPTH_TEST);


	Scene myScene;
	Camera cam;

	bool cmdRotateLeft = false, cmdRotateRight = false, cmdRotateUp = false, cmdRotateDown = false;
	bool moveforward;
	bool go = true;
	while (go)
	{
		SDL_Event incomingEvent;
		while (SDL_PollEvent(&incomingEvent))
		{
			ImGui_ImplSDL2_ProcessEvent(&incomingEvent);

			switch (incomingEvent.type)
			{
			case SDL_QUIT:

				go = false;
				break;

			case SDL_MOUSEMOTION:
				myScene.ChangeMouseMotionX(incomingEvent.motion.xrel);
				myScene.ChangeMouseMotionY(incomingEvent.motion.yrel);
			case SDL_KEYDOWN:

				switch (incomingEvent.key.keysym.sym)
				{
				case SDLK_DOWN:
					cmdRotateDown = true;
					break;
				case SDLK_UP:
					cmdRotateUp = true;
					break;
				case SDLK_LEFT:
					cmdRotateLeft = true;
					break;
				case SDLK_RIGHT:
					cmdRotateRight = true;
					break;
				case SDLK_a:
					break;
				case SDLK_d:
					break;
				case SDLK_w:
					break;
				case SDLK_s:
					break;
				}
				break;

			case SDL_KEYUP:
				switch (incomingEvent.key.keysym.sym)
				{
				case SDLK_DOWN:
					cmdRotateDown = false;
					break;
				case SDLK_UP:
					cmdRotateUp = false;
					break;
				case SDLK_LEFT:
					cmdRotateLeft = false;
					break;
				case SDLK_RIGHT:
					cmdRotateRight = false;
					break;
				case SDLK_a:
					break;
				case SDLK_d:
					break;
				case SDLK_w:
					break;
				case SDLK_s:
					break;
				}
				break;
			}
		}



		unsigned int current = SDL_GetTicks();
		float deltaTs = (float)(current - lastTime) / 1000.0f;
		lastTime = current;


		if (cmdRotateUp)    myScene.ChangeCameraAngleX(1 * deltaTs);
		if (cmdRotateDown)  myScene.ChangeCameraAngleX(-1 * deltaTs);
		if (cmdRotateLeft)  myScene.ChangeCameraAngleY(1 * deltaTs);
		if (cmdRotateRight) myScene.ChangeCameraAngleY(-1 * deltaTs);
		myScene.Update(deltaTs);


		// Draw our world
		// --------------------------------------------

		// Specify the colour to clear the framebuffer to
		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		// This writes the above colour to the colour part of the framebuffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


		myScene.Draw();


		// Draw GUI
		// --------------------------------------------

		// Start the Dear ImGui frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplSDL2_NewFrame();
		ImGui::NewFrame();


		// Our showLightingWindow variable is a state that is kept from frame-to-frame
		// It's the visibility of the GUI window
		// So we only draw the contents of the window if its actually visible
		if (showLightingWindow)
		{
			// Create a window, give it a name
			// All ImGui commands after this to create widgets will be added to the window
			ImGui::Begin("Lighting Controls");

			// This is how you add a bit of text to the window


			// Here, we do the same sort of thing several times for different properties:
			//  1. Get a state from the scene
			//  2. Use the GUI to present an editor for it
			//  3. Send it back to the scene in case it's changed
			ImGui::Text("Reflection!");
			ImGui::Image(
				(ImTextureID)(intptr_t)myScene.getReflectionTex(),
				ImVec2(256, 256),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);


			ImGui::SameLine();
			//ImGui::Text("Refraction!");
			ImGui::Image(
				(ImTextureID)(intptr_t)myScene.getRefractionTex(),
				ImVec2(256, 256),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);


			// This is a checkbox for whether or not the light is rotating
			bool currentAnimLight = myScene.GetAnimateLight();
			ImGui::Checkbox("Animate Light", &currentAnimLight);
			myScene.SetAnimateLight(currentAnimLight);

			// Checkbox for the centre cube's animation
			bool currentAnimCube = myScene.GetAnimateCube();
			ImGui::Checkbox("Animate Water", &currentAnimCube);
			myScene.SetAnimateCube(currentAnimCube);

			// Slider for the cube's rotation angle
			float cubeAngle = myScene.GetCubeAngle();
			ImGui::SliderFloat("Water Angle", &cubeAngle, 0.0f, 2.0f * 3.141592653589793238462643383);
			myScene.SetCubeAngle(cubeAngle);

			// Showing how to insert text into a string and also get FPS!!
			ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

			// We've finished adding stuff to the window
			ImGui::End();
		}

		// Render GUI to screen
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// This tells the renderer to actually show its contents to the screen
		// We'll get into this sort of thing at a later date - or just look up 'double buffering' if you're impatient :P
		SDL_GL_SwapWindow(window);


		// Limiter in case we're running really quick
		if (deltaTs < (1.0f / 50.0f))	// not sure how accurate the SDL_Delay function is..
		{
			SDL_Delay((unsigned int)(((1.0f / 50.0f) - deltaTs) * 1000.0f));
		}
	}

	// If we get outside the main game loop, it means our user has requested we exit

	// Shut down GUI system
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL2_Shutdown();
	ImGui::DestroyContext();

	// Our cleanup phase, hopefully fairly self-explanatory ;)
	SDL_GL_DeleteContext(glcontext);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
