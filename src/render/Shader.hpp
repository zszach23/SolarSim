// ============================================================================
// Shader
// 
// Data container for storing a shader program
// ============================================================================

#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Shader
{
public:

public:
    Shader(std::string vertexPath, std::string fragmentPath);
    ~Shader();

    GLuint GetProgramID() const;

    void UseProgram();

    void SetBool(const std::string& name, bool value);
    void SetInt(const std::string& name, int value);
    void SetFloat(const std::string& name, float value);
    void SetMat4(const std::string& name, glm::mat4 value);

private:
    GLuint ProgramID;

private:
    GLuint CompileShader(GLuint type, const std::string& source);
    bool CheckCompilationError(GLuint shader);
    GLuint CreateShaderProgram(GLuint vertexShader, GLuint fragmentShader);
    bool CheckLinkingError(GLuint program);

};