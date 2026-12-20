#ifndef CHESS_HPP
#define CHESS_HPP
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shader.hpp"

class Rectangle {
    public:
        glm::vec2 screen;


        Rectangle(glm::vec2 screen) : screen(screen) {
            float vertices[] = {
                // Position         Color
                -1.0f, 1.0f, 0.0f,  0.0f, 0.0f, 0.0f, // 0 top left
                1.0f, 1.0f, 0.0f,   0.0f, 0.0f, 0.0f, // 1 top right
                -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, 0.0f, // 2 bottom left
                1.0f, -1.0f, 0.0f,   0.0f, 0.0f, 0.0f // 3 bottom right
            };

            unsigned int indices[] = {
                2, 0, 1,
                2, 1, 3
            };

            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);
            glBindVertexArray(VAO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 24, vertices, GL_STATIC_DRAW);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * 6, indices, GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
            glEnableVertexAttribArray(1);
            glBindVertexArray(0);
        }

        void Rect(glm::vec2 position, glm::vec2 size) {
            rectangles.emplace_back(position.x, position.y, size.x, size.y);
        }

        void Draw(Shader &shader) {
            shader.use();
            glBindVertexArray(VAO);
            for(int i = 0; i < rectangles.size(); i++) {
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(rectangles[i].position.x, rectangles[i].position.y, 0.0f));
                model = glm::scale(model, glm::vec3(rectangles[i].size.x, rectangles[i].size.y, 1.0f));
                shader.setMat4("model", model);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
        }

    private:
        unsigned int VAO, VBO, EBO;
        struct Piece {
            glm::vec2 position;
            glm::vec2 size;
            unsigned int textureID;
        };
        std::vector<Piece> rectangles; 
};

#endif