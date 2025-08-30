#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

#include <fstream>

class Shader
{
public:
	Shader(const char* vertexPath, const char* fragmentPath);

	inline void Use() { glUseProgram(ID); }
	inline void SetBool(const char* name, bool value) const { glUniform1i(glGetUniformLocation(ID, name), (int)value); }
	inline void SetInt(const char* name, int value) const { glUniform1i(glGetUniformLocation(ID, name), value); }
	inline void SetFloat(const char* name, float value) const { glUniform1f(glGetUniformLocation(ID, name), value); }
	inline void SetVec3(const char* name, float x, float y, float z) const { glUniform3f(glGetUniformLocation(ID, name), x, y, z); }
	inline void SetVec3(const char* name, glm::vec3 vec) const { glUniform3f(glGetUniformLocation(ID, name), vec.x, vec.y, vec.z); }
	inline void SetMat4(const char* name, glm::mat4 value) const { glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, glm::value_ptr(value)); }

	unsigned int ID;
};

#endif