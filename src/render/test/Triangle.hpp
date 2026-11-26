// ============================================================================
// Triangle
//
// Triangle using Shader class
// ============================================================================

#pragma once

#include "Shader.hpp"

#include <string>

class Triangle
{
public:

public:
    Triangle();
    ~Triangle();

    void Render();

private:
    std::string vertexPath = std::string(ASSET_DIR) + "/shaders/triangle.vert";
    std::string fragmentPath = std::string(ASSET_DIR) + "/shaders/triangle.frag";
    Shader shaderComponent;

    const float vertices[9] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };

    GLuint VBO;
    GLuint VAO;

private:
    void SetVertexData();

};