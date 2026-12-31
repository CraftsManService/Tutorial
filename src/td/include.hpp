#ifndef INCLUDE_HPP
#define INCLUDE_HPP
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../shader.hpp"

class TowerDefense {
    public:
        TowerDefense(GLFWwindow* window) {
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

        void enemy(glm::vec2 position, glm::vec2 size, unsigned int textureID, int entityType, int health) {
            enemies.push_back({position, size, glm::vec2(0.0f, 0.0f), textureID, enemyCurrentIdentifier, entityType, health});
            enemyCurrentIdentifier++;
        }

        void tower(glm::vec2 position, glm::vec2 size, unsigned int textureID, int towerType) {
            towers.push_back({position, size, textureID, towerCurrentIdentifier, towerType});
            towerCurrentIdentifier++;
        }

    private:
        unsigned int VAO, VBO, EBO;
        int scrWidth;
        int scrHeight;
        int enemyCurrentIdentifier = 0;
        struct Enemy {
            //manual
            glm::vec2 position;
            glm::vec2 size;
            glm::vec2 velocity;
            unsigned int textureID;
            int identifier;
            int entityType;
            int health;

            //automatic
            glm::vec2 direction;
        };
        std::vector<Enemy> enemies;

        int towerCurrentIdentifier = 0;
        struct Tower {
            //manual
            glm::vec2 position;
            glm::vec2 size;
            unsigned int textureID;
            int identifier;
            int towerType;

            //automatic
        };
        std::vector<Tower> towers;

        int projectileCurrentIdentifier = 0;
        struct Projectile {
            //manual
            glm::vec2 position;
            glm::vec2 size;
            glm::vec2 velocity;
            glm::vec2 direction;
            unsigned int textureID;
            int identifier;
            int projectileType;

            //automatic
        };
        std::vector<Projectile> projectiles;
};

#endif