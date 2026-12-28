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

class Camera2D {
public:
    glm::vec2 position; // position
    float zoom; // zoom

    Camera2D(float width, float height) // constructor
        : position(0.0f, 0.0f), zoom(1.0f) 
    {
        m_Width = width; // sets member width
        m_Height = height; // sets member height
        updateMatrices(); // sets up the matrices
    }

    void updateMatrices() {
        float left   = position.x - (m_Width  / 2.0f) / zoom; // gets the left
        float right  = position.x + (m_Width  / 2.0f) / zoom; // gets the right
        float bottom = position.y - (m_Height / 2.0f) / zoom; // gets the bottom
        float top    = position.y + (m_Height / 2.0f) / zoom; // gets the top

        m_ViewProjectionMatrix = glm::ortho(left, right, bottom, top, -1.0f, 1.0f); // sets the view projection matrix
    }

    void move(const glm::vec2& offset) { position += offset; updateMatrices(); } // moves camera
    void setPosition(const glm::vec2& newPos) { position = newPos; updateMatrices(); } // sets camera
    void setZoom(float newZoom) { zoom = newZoom; updateMatrices(); } // sets zoom

    glm::mat4 getViewProjectionMatrix() const { return m_ViewProjectionMatrix; } // returns view projection matrix

private:
    float m_Width;
    float m_Height;
    glm::mat4 m_ViewProjectionMatrix;
};

#endif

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

        void rect(glm::vec2 pos, glm::vec2 size, unsigned int textureID, glm::vec2 hitbox = glm::vec2(1.0f, 1.0f)) {
            rectangles.push_back({pos, size, textureID, currentIdentifier, hitbox});
            currentIdentifier++;
        }

        void draw(Shader &shader, Camera2D &camera) {
            shader.use(); // uses shader
            glActiveTexture(GL_TEXTURE0); // sets all shaders to the first slot
            shader.setInt("modelTexture", 0); // sets the model to use the first slot
            shader.setMat4("camera", camera.getViewProjectionMatrix());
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

        void input(float deltaTime, GLFWwindow* window, Camera2D &camera) {
            model* player = nullptr;
            for(auto& rect : rectangles) {if(rect.identifier == 0) {player = &rect;}}
            player->velocity.x = 0.0f;
            int animation = 0;

            if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {player->velocity.x = -0.5f; animation = 1; if(player) {player->facingLeft = true;}}
            if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {player->velocity.x = 0.5f; animation = 1; if(player) {player->facingLeft = false;}}
            if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && player->grounded) {player->grounded = false; player->velocity.y = 1.0f;}
            static float attack = 1.0f; if(glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS && attack >= 0.75f) {attack = 0.0f;} // makes a timer that only activates before the first frame

            animatePlayer(deltaTime, animation);
            if(attack < 0.5f) {player->textureID = 10 + (int)(attack / 0.1f); player->velocity.x = 0.0f;} attack += deltaTime; // ticks down from deltaTime, every 0.15 seconds it ticks the animation

            physics(deltaTime, window, 0);
            camera.setPosition(player->position); // sets camera to player position
        }

        void physics(float deltaTime, GLFWwindow* window, int identifier) {
            model* entity = nullptr;
            for(auto& rect : rectangles) {if(rect.identifier == identifier) {entity = &rect;}}
            entity->velocity.y -= 3.0f * deltaTime;

            float entityHalfX = entity->size.x * entity->hitbox.x;
            float entityHalfY = entity->size.y * entity->hitbox.y;

            if(entity) {entity->position += entity->velocity * deltaTime;}
            entity->grounded = false;
            for(auto& rect : rectangles) {
                if(rect.identifier == identifier) continue;

                float rectHalfX = rect.size.x * rect.hitbox.x;
                float rectHalfY = rect.size.y * rect.hitbox.y;

                float entityTop = entity->position.y + entityHalfY;
                float entityBottom = entity->position.y - entityHalfY;
                float entityRight = entity->position.x + entityHalfX;
                float entityLeft = entity->position.x - entityHalfX;

                float rectTop = rect.position.y + rectHalfY;
                float rectBottom = rect.position.y - rectHalfY;
                float rectRight = rect.position.x + rectHalfX;
                float rectLeft = rect.position.x - rectHalfX;

                bool collisionX = entityRight >= rectLeft && entityLeft <= rectRight;
                bool collisionY = entityBottom <= rectTop && entityTop >= rectBottom;

                if(collisionX && collisionY) {
                    float overlapX = std::min(entityRight - rectLeft, rectRight - entityLeft);
                    float overlapY = std::min(entityTop - rectBottom, rectTop - entityBottom);

                    if (overlapX < overlapY) { // horizontal
                        if(entity->position.x < rect.position.x) { // left
                            entity->position.x = rectLeft - entityHalfX;
                            entity->velocity.x = 0.0f;
                        } else { // right
                            entity->position.x = rectRight + entityHalfX;
                            entity->velocity.x = 0.0f;
                        }
                    } else { // vertical
                        if(entity->position.y > rect.position.y && entity->velocity.y <= 0.0f) { // top
                            entity->grounded = true;
                            entity->position.y = rectTop + entityHalfY;
                            entity->velocity.y = 0.0f;
                            entity->velocity.y = 0.0f;
                        } else if(entity->velocity.y > 0.0f) { // bottom
                            entity->position.y = rectBottom - entityHalfY;
                            entity->velocity.y = 0.0f;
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
            glm::vec2 hitbox; // 1.0 = whole picture
            bool facingLeft = false;
            glm::vec2 velocity = glm::vec2(0.0f, 0.0f);
            bool grounded = false;
        };
        std::vector<model> rectangles;
};