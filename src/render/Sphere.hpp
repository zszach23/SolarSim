// ============================================================================
// Sphere
//
// Updated sphere code
// ============================================================================

#pragma once

#include "Shader.hpp"

#include <GL/glew.h>
#include <vector>

class Sphere
{
public:

public:
    Sphere();
    ~Sphere();

    void Render();

private:
    std::string vertexPath = std::string(ASSET_DIR) + "/shaders/sphere.vert";
    std::string fragmentPath = std::string(ASSET_DIR) + "/shaders/sphere.frag";
    Shader shaderComponent;

    GLuint VBO;
    GLuint VAO;
    GLuint EBO;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    const int rings = 100;
    const int segments = 100;

private:
    void GenerateVertices();
    void GenerateIndices();
    void SetMeshData();
};