// ============================================================================
// Sphere
//
// Updated sphere
// ============================================================================

#include "Sphere.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/common.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <GLFW/glfw3.h>

Sphere::Sphere()
    : shaderComponent(vertexPath, fragmentPath),
      VBO(0),
      VAO(0),
      EBO(0)
{
    GenerateVertices();
    GenerateIndices();
    SetMeshData();
}

Sphere::~Sphere()
{
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Sphere::Render()
{
    shaderComponent.UseProgram();

    float angle = (float)glfwGetTime();

    glm::mat4 model = glm::mat4(1.0f);

    model = glm::rotate(
        model,
        angle,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glm::mat4 view = glm::lookAt(
        glm::vec3(0, 0, 3),
        glm::vec3(0, 0, 0),
        glm::vec3(0, 1, 0)
    );

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        640.0f / 480.0f,
        0.1f,
        100.0f
    );

    shaderComponent.SetMat4("model", model);
    shaderComponent.SetMat4("view", view);
    shaderComponent.SetMat4("projection", projection);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}

void Sphere::GenerateVertices()
{
    vertices.clear();

    for (int i = 0; i <= rings; i++)
    {
        float phi = glm::pi<float>() * i / rings;
        float ringRadius = glm::sin(phi);

        float y = glm::cos(phi);

        for (int j = 0; j <= segments; j++)
        {
            float theta = 2 * glm::pi<float>() * j / segments;

            float x = ringRadius * glm::cos(theta);
            float z = ringRadius * glm::sin(theta);

            // Position
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);  

            // Normal
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z); 
        }
    }
}

void Sphere::GenerateIndices()
{
    indices.clear();
    const int columns = segments + 1;

    for (int i = 0; i < rings; i++)
    {
        for (int j = 0; j < segments; j++)
        {
            unsigned int first  = i * columns + j;
            unsigned int second = first + columns;

            indices.push_back(first);   
            indices.push_back(second);      
            indices.push_back(first + 1);
            indices.push_back(first + 1); 
            indices.push_back(second);    
            indices.push_back(second + 1);
        }
    }
}

void Sphere::SetMeshData()
{
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}