#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <cstdarg>

#include "shader.h"

inline void ShowShaderError(const char* title, const char* message, ...)
{
	char buffer[256];
	va_list args;
	va_start(args, message);
	vsprintf_s(buffer, message, args);

	MessageBox(nullptr, buffer, title, MB_ICONERROR | MB_OK);

	va_end(args);
}

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
	char* vShaderCode;
	char* fShaderCode;

	std::ifstream vShaderFile(vertexPath, std::ios::in | std::ios::binary | std::ios::ate);
	std::ifstream fShaderFile(fragmentPath, std::ios::in | std::ios::binary | std::ios::ate);
	std::streamsize size;

	if (!vShaderFile.is_open())
		ShowShaderError("Shader Error", "Vertex file not found");
	if (!fShaderFile.is_open())
		ShowShaderError("Shader Error", "Fragment file not found");

	//Ensure ifstream objects can throw exceptions
	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try
	{
		size = vShaderFile.tellg();
		vShaderFile.seekg(0, std::ios::beg);
		vShaderCode = new char[size + 1];
		vShaderFile.read(vShaderCode, size);
		vShaderCode[size] = '\0';

		size = fShaderFile.tellg();
		fShaderFile.seekg(0, std::ios::beg);
		fShaderCode = new char[size + 1];
		fShaderFile.read(fShaderCode, size);
		fShaderCode[size] = '\0';
	}
	catch (const std::ios_base::failure& e){
		ShowShaderError("Shader Error", "Failed to read shader");
	}

	//Compile shaders
	unsigned int vertex, fragment;
	int success;
	char infoLog[512];

	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, nullptr);
	glCompileShader(vertex);
	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
	if (!success){
		glGetShaderInfoLog(vertex, 512, nullptr, infoLog);
		ShowShaderError("Shader Error", "Vertex compilation failed: %s", infoLog);
	}

	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fShaderCode, nullptr);
	glCompileShader(fragment);
	glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
	if (!success){
		glGetShaderInfoLog(fragment, 512, nullptr, infoLog);
		ShowShaderError("Shader Error", "Fragment compilation failed: %s", infoLog);
	}

	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);

	//Print linking errors if any
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success){
		glGetProgramInfoLog(ID, 512, nullptr, infoLog);
		ShowShaderError("Shader Error", "Program linking failed: %s", infoLog);
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);
	delete[] vShaderCode;
	delete[] fShaderCode;
}