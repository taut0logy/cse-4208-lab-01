#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
#define PI 3.14159265359f

// Global transformation variables
float carPosX = 0.0f;
float carPosY = 0.0f;
float carRotation = 0.0f;
float carScale = 1.0f;
float wheelRotation = 0.0f;

// VAOs and VBOs for different parts
unsigned int bodyVAO, bodyVBO;
unsigned int topVAO, topVBO;
unsigned int windowVAO, windowVBO;
unsigned int wheelVAO, wheelVBO;
unsigned int groundVAO, groundVBO;

void initGeometry() {
    // car body (rectangle) - centered at (0,0) relative to car center
    // width 1.0, height 0.4
    float bodyVertices[] = {
        // x, y, z
         0.5f,  0.2f, 0.0f,  // top right
         0.5f, -0.2f, 0.0f,  // bottom right
        -0.5f, -0.2f, 0.0f,  // bottom left
        -0.5f,  0.2f, 0.0f   // top left 
    };
    unsigned int bodyIndices[] = {
        0, 1, 3, 
        1, 2, 3
    };
    unsigned int bodyEBO;

    glGenVertexArrays(1, &bodyVAO);
    glGenBuffers(1, &bodyVBO);
    glGenBuffers(1, &bodyEBO);

    glBindVertexArray(bodyVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bodyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bodyVertices), bodyVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bodyEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(bodyIndices), bodyIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // car top (trapezoid/window) - sits on top of body
    // bottom width 0.6, top width 0.4, height 0.3
    // offset y by +0.2 (top of body)
    float topVertices[] = {
         0.2f,  0.5f, 0.0f,  // top right
         0.3f,  0.2f, 0.0f,  // top left
        -0.3f,  0.2f, 0.0f,  // bottom left
        -0.2f,  0.5f, 0.0f   // bottom right
    };
    unsigned int topIndices[] = {
        0, 1, 3,
        1, 2, 3
    };
    unsigned int topEBO;

    glGenVertexArrays(1, &topVAO);
    glGenBuffers(1, &topVBO);
    glGenBuffers(1, &topEBO);

    glBindVertexArray(topVAO);
    glBindBuffer(GL_ARRAY_BUFFER, topVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(topVertices), topVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, topEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(topIndices), topIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // windows
    float windowVertices[] = {
        // left window
        -0.28f, 0.22f, 0.0f, // 0 BL
        -0.02f, 0.22f, 0.0f, // 1 BR
        -0.02f, 0.45f, 0.0f, // 2 TR
        -0.19f, 0.45f, 0.0f, // 3 TL
        // right window
         0.02f, 0.22f, 0.0f, // 4 BL
         0.28f, 0.22f, 0.0f, // 5 BR
         0.20f, 0.45f, 0.0f, // 6 TR
         0.02f, 0.45f, 0.0f  // 7 TL
    };
    unsigned int windowIndices[] = {
        0, 1, 3,  1, 2, 3,   // left
        4, 5, 7,  5, 6, 7    // right
    };
    unsigned int windowEBO;
    glGenVertexArrays(1, &windowVAO);
    glGenBuffers(1, &windowVBO);
    glGenBuffers(1, &windowEBO);
    glBindVertexArray(windowVAO);
    glBindBuffer(GL_ARRAY_BUFFER, windowVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(windowVertices), windowVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, windowEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(windowIndices), windowIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // wheel
    std::vector<float> wheelVerts;
    // center
    wheelVerts.push_back(0.0f); wheelVerts.push_back(0.0f); wheelVerts.push_back(0.0f);
    // perimeter (16 segments)
    int segments = 16;
    float radius = 0.15f;
    for(int i = 0; i <= segments; ++i) {
        float theta = i * 2.0f * PI / segments;
        wheelVerts.push_back(radius * cos(theta));
        wheelVerts.push_back(radius * sin(theta));
        wheelVerts.push_back(0.0f);
    }
    
    glGenVertexArrays(1, &wheelVAO);
    glGenBuffers(1, &wheelVBO);
    glBindVertexArray(wheelVAO);
    glBindBuffer(GL_ARRAY_BUFFER, wheelVBO);
    glBufferData(GL_ARRAY_BUFFER, wheelVerts.size() * sizeof(float), wheelVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // ground
    float groundVertices[] = {
        -1.0f, -0.5f, 0.0f,
         1.0f, -0.5f, 0.0f
    };
    glGenVertexArrays(1, &groundVAO);
    glGenBuffers(1, &groundVBO);
    glBindVertexArray(groundVAO);
    glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(groundVertices), groundVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

int main()
{
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "CSE 4208 Lab 01: 2D Car Animation", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // build and compile our shader program
    Shader shader("car.vs", "car.fs");

    initGeometry();

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();

        glm::mat4 globalTransform = glm::mat4(1.0f); // Identity
        globalTransform = glm::translate(globalTransform, glm::vec3(carPosX, carPosY, 0.0f));
        globalTransform = glm::rotate(globalTransform, glm::radians(carRotation), glm::vec3(0.0f, 0.0f, 1.0f));
        globalTransform = glm::scale(globalTransform, glm::vec3(carScale, carScale, 1.0f));

        // draw Car Body
        shader.setMat4("transform", glm::value_ptr(globalTransform));
        
        // Use glUniform4f directly for color as convenient
        int colorLoc = glGetUniformLocation(shader.ID, "color");
        
        // Body Color: Red
        glUniform4f(colorLoc, 0.8f, 0.2f, 0.2f, 1.0f); 
        glBindVertexArray(bodyVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // draw Car Top
        glUniform4f(colorLoc, 0.2f, 0.2f, 0.8f, 1.0f); // Blue
        glBindVertexArray(topVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // draw Windows
        glUniform4f(colorLoc, 0.6f, 0.8f, 1.0f, 1.0f); // Light Blue
        glBindVertexArray(windowVAO);
        glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0);

        // draw Wheels
        // Wheel positions relative to car center
        float wheelY = -0.2f;
        float wheelX[] = { -0.3f, 0.3f };

        for(int i=0; i<2; i++) {
             // Wheel Transform = Global * Translate(LocalPos) * Rotate(WheelRot)
             glm::mat4 wheelMat = globalTransform;
             wheelMat = glm::translate(wheelMat, glm::vec3(wheelX[i], wheelY, 0.0f));
             wheelMat = glm::rotate(wheelMat, glm::radians(wheelRotation), glm::vec3(0.0f, 0.0f, 1.0f));
             
             shader.setMat4("transform", glm::value_ptr(wheelMat));
             
             // Wheel Color: Black
             glUniform4f(colorLoc, 0.1f, 0.1f, 0.1f, 1.0f);
             glBindVertexArray(wheelVAO);
             // Draw Fan (17 vertices: center + 16 perimeter + 1 closure)
             glDrawArrays(GL_TRIANGLE_FAN, 0, 18);
             
             // White Line to show rotation
             glUniform4f(colorLoc, 1.0f, 1.0f, 1.0f, 1.0f);
             glDrawArrays(GL_LINES, 0, 2);
        }
        
        // Ground
        glm::mat4 groundMat = glm::mat4(1.0f);
        shader.setMat4("transform", glm::value_ptr(groundMat));
        glUniform4f(colorLoc, 0.5f, 0.5f, 0.5f, 1.0f); // Grey
        glBindVertexArray(groundVAO);
        glDrawArrays(GL_LINES, 0, 2);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &bodyVAO);
    glDeleteBuffers(1, &bodyVBO);
    glDeleteVertexArrays(1, &topVAO);
    glDeleteBuffers(1, &topVBO);
    glDeleteVertexArrays(1, &windowVAO);
    glDeleteBuffers(1, &windowVBO);
    glDeleteVertexArrays(1, &wheelVAO);
    glDeleteBuffers(1, &wheelVBO);
    glDeleteVertexArrays(1, &groundVAO);
    glDeleteBuffers(1, &groundVBO);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
        
    // Transformations
    float speed = 0.001f;
    float rotSpeed = 0.2f;
    float scaleSpeed = 0.001f;
    
    // Translation (WASD)
    float wheelRadius = 0.15f;
    float angleChange = (speed / wheelRadius) * float(180 / PI); 

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) carPosY += speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) carPosY -= speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        carPosX -= speed;
        wheelRotation += angleChange; // Move Left
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        carPosX += speed;
        wheelRotation -= angleChange; // Move Right
    }
    
    // Rotation (Q/E)
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) carRotation += rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) carRotation -= rotSpeed;
    
    // Scaling (Z/X)
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) carScale += scaleSpeed;
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        if (carScale > 0.1f) carScale -= scaleSpeed;
    }
    
    // Wheel Rotation (R/T)
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) wheelRotation -= rotSpeed * 3.0f;
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) wheelRotation += rotSpeed * 3.0f;

    // Screen Wrapping
    float halfSize = 0.5f * carScale;
    float limitX = 1.0f + halfSize;
    float limitY = 1.0f + halfSize;

    if (carPosX > limitX) carPosX = -limitX;
    if (carPosX < -limitX) carPosX = limitX;
    if (carPosY > limitY) carPosY = -limitY;
    if (carPosY < -limitY) carPosY = limitY;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
