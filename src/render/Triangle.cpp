// ============================================================================
// Triangle
// 
// Triangle with Shader class
// ============================================================================

#include "Triangle.hpp"

#include "Shader.hpp"

#include <GL/glew.h>

Triangle::Triangle()
    : shaderComponent(vertexPath, fragmentPath),
      VBO(0),
      VAO(0)
{
    SetVertexData();
}

Triangle::~Triangle()
{
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Triangle::Render()
{
    shaderComponent.UseProgram();
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Triangle::SetVertexData()
{
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}