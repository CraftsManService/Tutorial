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
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            float vertices[] = {
                // Position         Texture Coords
                -1.0f, 1.0f, 0.0f,  0.0f, 1.0f, // 0 top left
                1.0f, 1.0f, 0.0f,   1.0f, 1.0f, // 1 top right
                -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, // 2 bottom left
                1.0f, -1.0f, 0.0f,   1.0f, 0.0f // 3 bottom right
            };

            unsigned int indices[] = {
                2, 0, 1,
                2, 1, 3
            };

            // Reserve area in GPU
            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);

            // Records all of these settings in this VAO
            glBindVertexArray(VAO);

            // Copies verticies from CPU to GPU
            glBindBuffer(GL_ARRAY_BUFFER, VBO); // Selects current active Data Buffer
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // (Target Slot, # of Bytes, Data Array, Hint)

            // Copies Indices from CPU to GPU
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO); // Selects current active Index Buffer
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * 6, indices, GL_STATIC_DRAW); // How many bytes to copy

            // Defines each part of the Vertices
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0); // (Target, # of Vertices, Value Type, Normalize?, Stride, Offset)
            glEnableVertexAttribArray(0); // Attribute 0, position

            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float))); // (Target, # of Vertices, Value Type, Normalize?, Stride, Offset)
            glEnableVertexAttribArray(1); // Attribute 1, texture coords

            glBindVertexArray(0); // Finishes VAO
        }

        void Rect(glm::vec2 position, glm::vec2 size, unsigned int textureID) {
            rectangles.push_back({position, size, textureID});
        }

        void Draw(Shader &shader) {
            shader.use();
            glActiveTexture(GL_TEXTURE0);
            shader.setInt("pieceTexture", 0);
            glBindVertexArray(VAO);
            for(int i = 0; i < rectangles.size(); i++) {
                glBindTexture(GL_TEXTURE_2D, rectangles[i].textureID);
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(rectangles[i].position.x, rectangles[i].position.y, 0.0f));
                model = glm::scale(model, glm::vec3(rectangles[i].size.x, rectangles[i].size.y, 1.0f));
                shader.setMat4("model", model);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
            glBindVertexArray(0);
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