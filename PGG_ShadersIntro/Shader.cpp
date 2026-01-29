#include <fstream>
#include "Shader.h"

Shader::Shader(const std::string v, const std::string f, const std::string g, const std::string tcs,
	const std::string tes)
{

	std::ifstream vertFile(v);
	char* vShaderText = NULL;

	if (vertFile.is_open())
	{
		// Find out how many characters are in the file
		vertFile.seekg(0, vertFile.end);
		int length = (int)vertFile.tellg();
		vertFile.seekg(0, vertFile.beg);

		// Create our buffer
		vShaderText = new char[length + 1];

		// Transfer data from file to buffer
		vertFile.read(vShaderText, length);

		// Check it reached the end of the file
		if (!vertFile.eof())
		{
			vertFile.close();
			std::cerr << "WARNING: could not read vertex shader from file: " << v << std::endl;
			return;
		}

		// Find out how many characters were actually read
		length = (int)vertFile.gcount();

		// Needs to be NULL-terminated
		vShaderText[length] = 0;

		vertFile.close();
	}
	else
	{
		std::cerr << "WARNING: could not open vertex shader from file: " << v << std::endl;
		return;
	}



	std::ifstream fragFile(f);
	char* fShaderText = NULL;

	if (fragFile.is_open())
	{
		// Find out how many characters are in the file
		fragFile.seekg(0, fragFile.end);
		int length = (int)fragFile.tellg();
		fragFile.seekg(0, fragFile.beg);

		// Create our buffer
		fShaderText = new char[length + 1];

		// Transfer data from file to buffer
		fragFile.read(fShaderText, length);

		// Check it reached the end of the file
		if (!fragFile.eof())
		{
			fragFile.close();
			std::cerr << "WARNING: could not read fragment shader from file: " << f << std::endl;
			return;
		}

		// Find out how many characters were actually read
		length = (int)fragFile.gcount();

		// Needs to be NULL-terminated
		fShaderText[length] = 0;

		fragFile.close();
	}
	else
	{
		std::cerr << "WARNING: could not open fragment shader from file: " << f << std::endl;
		return;
	}


	std::ifstream geometryFile(g);
	char* GShaderText = NULL;

	if (geometryFile.is_open())
	{
		// Find out how many characters are in the file
		geometryFile.seekg(0, geometryFile.end);
		int length = (int)geometryFile.tellg();
		geometryFile.seekg(0, geometryFile.beg);

		// Create our buffer
		GShaderText = new char[length + 1];

		// Transfer data from file to buffer
		geometryFile.read(GShaderText, length);

		// Check it reached the end of the file
		if (!geometryFile.eof())
		{
			geometryFile.close();
			std::cerr << "WARNING: could not read geometry shader from file: " << g << std::endl;
			return;
		}

		// Find out how many characters were actually read
		length = (int)geometryFile.gcount();
		// Needs to be NULL-terminated
		GShaderText[length] = 0;

		geometryFile.close();
	}

	std::ifstream tcsFile(tcs);
	char* TCSShaderText = NULL;

	if (tcsFile.is_open())
	{
		tcsFile.seekg(0, tcsFile.end);
		int length = (int)tcsFile.tellg();
		tcsFile.seekg(0, tcsFile.beg);

		TCSShaderText = new char[length + 1];
		tcsFile.read(TCSShaderText, length);

		if (!tcsFile.eof())
		{
			tcsFile.close();
			std::cerr << "WARNING: could not read TCS shader from file: " << tcs << std::endl;
			return;
		}

		length = (int)tcsFile.gcount();
		TCSShaderText[length] = 0;
		tcsFile.close();
	}

	std::ifstream tesFile(tes);
	char* TESShaderText = NULL;

	if (tesFile.is_open())
	{
		tesFile.seekg(0, tesFile.end);
		int length = (int)tesFile.tellg();
		tesFile.seekg(0, tesFile.beg);

		TESShaderText = new char[length + 1];
		tesFile.read(TESShaderText, length);

		if (!tesFile.eof())
		{
			tesFile.close();
			std::cerr << "WARNING: could not read TCS shader from file: " << tcs << std::endl;
			return;
		}

		length = (int)tesFile.gcount();
		TESShaderText[length] = 0;
		tesFile.close();
	}












	// The 'program' stores the shaders
	_shaderProgram = glCreateProgram();

	// Create the vertex shader
	GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
	// Give GL the source for it
	glShaderSource(vShader, 1, &vShaderText, NULL);
	delete[] vShaderText;
	// Compile the shader
	glCompileShader(vShader);
	// Check it compiled and give useful output if it didn't work!
	if (!CheckShaderCompiled(vShader))
	{
		std::cerr << "ERROR: failed to compile vertex shader" << std::endl;
		return;
	}
	// This links the shader to the program
	glAttachShader(_shaderProgram, vShader);

	// fragment shader
	GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fShader, 1, &fShaderText, NULL);
	delete[] fShaderText;
	glCompileShader(fShader);
	if (!CheckShaderCompiled(fShader))
	{
		std::cerr << "ERROR: failed to compile fragment shader" << std::endl;
		return;
	}
	glAttachShader(_shaderProgram, fShader);

	// geometry shader
	if (!g.empty() && GShaderText)
	{
		GLuint gShader = glCreateShader(GL_GEOMETRY_SHADER);
		glShaderSource(gShader, 1, &GShaderText, NULL);
		delete[] GShaderText;
		glCompileShader(gShader);
		if (!CheckShaderCompiled(gShader))
		{
			std::cerr << "ERROR: failed to compile geometry shader" << std::endl;
			return;
		}
		glAttachShader(_shaderProgram, gShader);
	}

	// tessellation control shader
	if (!tcs.empty() && TCSShaderText)
	{
		GLuint tcsShader = glCreateShader(GL_TESS_CONTROL_SHADER);
		glShaderSource(tcsShader, 1, &TCSShaderText, NULL);
		delete[] TCSShaderText;

		glCompileShader(tcsShader);
		if (!CheckShaderCompiled(tcsShader))
		{
			std::cerr << "ERROR: failed to compile tessellation control shader" << std::endl;
			return;
		}
		glAttachShader(_shaderProgram, tcsShader);
	}

	// tessellation evaluation shader
	if (!tes.empty() && TESShaderText)
	{
		GLuint tesShader = glCreateShader(GL_TESS_EVALUATION_SHADER);
		glShaderSource(tesShader, 1, &TESShaderText, NULL);
		delete[] TESShaderText;

		glCompileShader(tesShader);
		if (!CheckShaderCompiled(tesShader))
		{
			std::cerr << "ERROR: failed to compile tessellation evaluation shader" << std::endl;
			return;
		}
		glAttachShader(_shaderProgram, tesShader);
	}

	// This makes sure the vertex and fragment shaders connect together
	glLinkProgram(_shaderProgram);
	// Check this worked
	GLint linked;
	glGetProgramiv(_shaderProgram, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		GLsizei len;
		glGetProgramiv(_shaderProgram, GL_INFO_LOG_LENGTH, &len);

		GLchar* log = new GLchar[len + 1];
		glGetProgramInfoLog(_shaderProgram, len, &len, log);
		std::cerr << "ERROR: Shader linking failed: " << log << std::endl;
		delete[] log;

		return;
	}
}

bool Shader::CheckShaderCompiled(GLint shader)
{
	GLint compiled;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (!compiled)
	{
		GLsizei len;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);

		// OpenGL will store an error message as a string that we can retrieve and print
		GLchar* log = new GLchar[len + 1];
		glGetShaderInfoLog(shader, len, &len, log);
		std::cerr << "ERROR: Shader compilation failed: " << log << std::endl;
		delete[] log;

		return false;
	}
	return true;
}

void Shader::use()
{
	glUseProgram(_shaderProgram);
}

void Shader::setUniform(std::string uniform, glm::mat4 value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}
void Shader::setUniform(std::string uniform, glm::vec2 value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniform2fv(loc, 1, glm::value_ptr(value));
}
void Shader::setUniform(std::string uniform, glm::vec3 value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniform3fv(loc, 1, glm::value_ptr(value));
}
void Shader::setUniform(std::string uniform, glm::vec4 value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniform4f(loc, value.x, value.y, value.z, value.w);
}

void Shader::setUniform(std::string uniform, float value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniform1f(loc, value);
}

void Shader::setUniform(std::string uniform, int value)
{
	GLint loc = glGetUniformLocation(_shaderProgram, uniform.c_str());
	glUniform1i(loc, value);
}
