// ============================================================================
// Shader
//
// Data container for storing a shader
// ============================================================================

#include "Shader.hpp"

#include "../utils/FileIO.hpp"
#include "../utils/Logger.hpp"

#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>
#include <string>

Shader::Shader(std::string vertexPath, std::string fragmentPath)
{
    std::string vertexSource = FileIO::ReadTextFile(vertexPath);
    std::string fragmentSource = FileIO::ReadTextFile(fragmentPath);

    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    this->ProgramID = CreateShaderProgram(vertexShader, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader()
{
    glDeleteProgram(ProgramID);
}

GLuint Shader::GetProgramID() const
{
    return ProgramID;
}

void Shader::UseProgram()
{
    glUseProgram(ProgramID);
}

void Shader::SetBool(const std::string& name, bool value)
{
    GLint uniformLocation = glGetUniformLocation(ProgramID, name.c_str());
    glUniform1i(uniformLocation, value);
}

void Shader::SetInt(const std::string& name, int value)
{
    GLint uniformLocation = glGetUniformLocation(ProgramID, name.c_str());
    glUniform1i(uniformLocation, value);
}

void Shader::SetFloat(const std::string& name, float value)
{
    GLint uniformLocation = glGetUniformLocation(ProgramID, name.c_str());
    glUniform1f(uniformLocation, value);
}

void Shader::SetMat4(const std::string& name, glm::mat4 value)
{
    GLint uniformLocation = glGetUniformLocation(ProgramID, name.c_str());
    glUniformMatrix4fv(uniformLocation, 1, GL_FALSE, glm::value_ptr(value));
}

GLuint Shader::CompileShader(GLuint type, const std::string& source)
{
    GLuint shader = glCreateShader(type);

    const char* _source = source.c_str();
    glShaderSource(shader, 1, &_source, nullptr);

    glCompileShader(shader);

    CheckCompilationError(shader);

    return shader;
}

bool Shader::CheckCompilationError(GLuint shader)
{
    int success;
    int length = 512;
    char infoLog[length];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(shader, length, NULL, infoLog);
        Logger::LogEvent(ERROR, infoLog);
        return false;
    }
    else
    {
        Logger::LogEvent(INFO, "Shader Compiled");
        return true;
    }
}

GLuint Shader::CreateShaderProgram(GLuint vertexShader, GLuint fragmentShader)
{
    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    CheckLinkingError(program);

    return program;
}

bool Shader::CheckLinkingError(GLuint program)
{
    int success;
    int length = 512;
    char infoLog[length];
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        glGetProgramInfoLog(program, length, NULL, infoLog);
        Logger::LogEvent(ERROR, infoLog);
        return false;
    }
    else
    {
        Logger::LogEvent(INFO, "Program Linked");
        return true;
    }
}