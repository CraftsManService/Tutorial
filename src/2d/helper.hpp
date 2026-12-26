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

            for(int i = (int)rectangles.size() - 1; i >= 0; i--) { // loops through rectangles
                glBindTexture(GL_TEXTURE_2D, rectangles[i].textureID); // binds texture assigned to that number, next drawn thing will have it
                glm::mat4 model = glm::mat4(1.0f); // empty model
                model = glm::translate(model, glm::vec3(rectangles[i].position.x, rectangles[i].position.y, 0.0f)); // moved to position
                
                float width = rectangles[i].size.x;
                if(rectangles[i].facingLeft) {width = -width;} // negative = mirrored

                model = glm::scale(model, glm::vec3(width, rectangles[i].size.y, 1.0f)); // scaled appropriatly
                shader.setMat4("model", model); // sets model inside shader
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0); // draws rectangle
            }
            glBindVertexArray(0); // unbinds
        }

        void animatePlayer(float deltaTime, int animation = 0) {
            static int idleFrame = 0;
            static int walkFrame = 0;

            static float timer = 0.0f;
            for(auto& rect : rectangles) {
                if(rect.identifier == 0 && animation == 0) {
                    timer += deltaTime;
                    if(timer >= 0.25f) {
                        idleFrame++;
                        if(idleFrame > 4) {idleFrame = 1;}
                        rect.textureID = idleFrame;
                        timer = 0.0f;
                    }
                } else if(rect.identifier == 0 && animation == 1) {
                    timer += deltaTime;
                    if(timer >= 0.15f) {
                        walkFrame++;
                        if(walkFrame > 4) {walkFrame = 1;}
                        rect.textureID = walkFrame + 4;
                        timer = 0.0f;
                    }
                }
            }
        }

        void input(float deltaTime, GLFWwindow* window) {
            glm::vec2 velocity(0.0f, 0.0f);
            model* player = nullptr;
            for(auto& rect : rectangles) {if(rect.identifier == 0) {player = &rect;}}
            int animation = 0;

            static float gravity = 0.0f;
            static bool grounded = false;

            if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {velocity.x = -0.5f * deltaTime; animation = 1; if(player) {player->facingLeft = true;}}
            if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {velocity.x = 0.5f * deltaTime; animation = 1; if(player) {player->facingLeft = false;}}
            if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && grounded) {grounded = false; gravity = 1.0f;}
            static float attack = 1.0f; if(glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS && attack >= 0.75f) {attack = 0.0f;} // makes a timer that only activates before the first frame

            animatePlayer(deltaTime, animation);
            if(attack < 0.5f) {player->textureID = 10 + (int)(attack / 0.1f); velocity.x = 0.0f;} attack += deltaTime; // ticks down from deltaTime, every 0.15 seconds it ticks the animation

            gravity -= 3.0f * deltaTime;
            velocity.y = gravity * deltaTime;

            if(player) {player->position += velocity;}
            for(auto& rect : rectangles) {
                if(rect.identifier == 0) continue;

                float playerTop = player->position.y + 0.1f;
                float playerBottom = player->position.y - 0.1f;
                float playerRight = player->position.x + 0.08f;
                float playerLeft = player->position.x - 0.08f;

                float rectTop = rect.position.y + rect.size.y;
                float rectBottom = rect.position.y - rect.size.y;
                float rectRight = rect.position.x + rect.size.x;
                float rectLeft = rect.position.x - rect.size.x;

                bool collisionX = playerRight >= rectLeft && playerLeft <= rectRight;
                bool collisionY = playerBottom <= rectTop && playerTop >= rectBottom;

                if(collisionX && collisionY) {
                    float overlapX = std::min(playerRight - rectLeft, rectRight - playerLeft);
                    float overlapY = std::min(playerTop - rectBottom, rectTop - playerBottom);

                    if (overlapX < overlapY) { // horizontal
                        if(player->position.x < rect.position.x) { // left
                            player->position.x = rectLeft - 0.08f;
                            velocity.x = 0.0f;
                        } else { // right
                            player->position.x = rectRight + 0.08f;
                            velocity.x = 0.0f;
                        }
                    } else { // vertical
                        if(player->position.y > rect.position.y && velocity.y <= 0.0f) { // top
                            grounded = true;
                            player->position.y = rectTop + 0.1f;
                            velocity.y = 0.0f;
                            gravity = 0.0f;
                        } else if(velocity.y > 0.0f) { // bottom
                            player->position.y = rectBottom - 0.1f;
                            velocity.y = 0.0f;
                        }
                    }
                }
            }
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
            bool facingLeft = false;
        };
        std::vector<model> rectangles;
};

#endif