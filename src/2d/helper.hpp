#ifndef HELPER_HPP
#define HELPER_HPP
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../shader.hpp"

class engine2D {
    public:
        engine2D(GLFWwindow* window) {
            glfwGetWindowSize(window, &scrWidth, &scrHeight);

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

        void rect(glm::vec2 pos, glm::vec2 size, unsigned int textureID) {
            rectangles.push_back({pos, size, textureID, currentIdentifier});
            currentIdentifier++;
        }

        void draw(Shader &shader) {
            shader.use(); // uses shader
            glActiveTexture(GL_TEXTURE0); // sets all shaders to the first slot
            shader.setInt("modelTexture", 0); // sets the model to use the first slot
            glBindVertexArray(VAO); // activates previous setup

            for(int i = 0; i < rectangles.size(); i++) { // loops through rectangles
                glBindTexture(GL_TEXTURE_2D, rectangles[i].textureID); // binds texture assigned to that number, next drawn thing will have it
                glm::mat4 model = glm::mat4(1.0f); // empty model
                model = glm::translate(model, glm::vec3(rectangles[i].position.x, rectangles[i].position.y, 0.0f)); // moved to position
                model = glm::scale(model, glm::vec3(rectangles[i].size.x, rectangles[i].size.y, 1.0f)); // scaled appropriatly
                shader.setMat4("model", model); // sets model inside shader
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0); // draws rectangle
            }
            glBindVertexArray(0); // unbinds
        }

        void animatePlayer(int animation = 0) {
            static int idleFrame = 0;
            for(auto& rect : rectangles) {
                if(rect.identifier == 0 && animation == 0) {
                    idleFrame++;
                    if(idleFrame % 320 == 0) {
                        rect.textureID = idleFrame/320;
                    }
                }
            }
            if(idleFrame >= 1280) {idleFrame = 0;}
        }

    private:
        unsigned int VAO, VBO, EBO;
        int scrWidth;
        int scrHeight;
        int currentIdentifier = 0;
        struct model {
            glm::vec2 position;
            glm::vec2 size;
            unsigned int textureID;
            int identifier;
        };
        std::vector<model> rectangles;
};

#endif