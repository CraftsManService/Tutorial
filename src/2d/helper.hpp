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

        void rect(glm::vec2 pos, glm::vec2 size, unsigned int textureID, glm::vec2 hitbox = glm::vec2(1.0f, 1.0f), bool canCollide = true, int hp = 100, int entityType = 0) {
            rectangles.push_back({pos, size, textureID, currentIdentifier, hitbox, canCollide, hp, entityType});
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
                shader.setMat4("model", model); // sets model inside 
                shader.setInt("hurt", rectangles[i].hurtTime > 0.0f);

                if(rectangles[i].identifier != 0 && rectangles[i].hp <= 0) {/*rectangles[i].canCollide = true;*/ continue;} // don't draw dead enemies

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
            if(player->grounded) {player->velocity.x = 0.0f;}
            int animation = 0;
            bool alive = player->hp > 0;
            static bool damaging = false;
            bool hit = player-> textureID == 11 && !damaging;
            damaging = player->textureID == 11;
            player->invulnerableTime -= deltaTime; // ticks down invulnerability

            if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS && player->grounded && alive) {player->velocity.x = -0.5f; animation = 1; if(player) {player->facingLeft = true;}}
            if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS && player->grounded && alive) {player->velocity.x = 0.5f; animation = 1; if(player) {player->facingLeft = false;}}
            if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && player->grounded && alive) {player->grounded = false; player->velocity.y = 1.0f;}
            static float attack = 1.0f; if(glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS && attack >= 0.6f && alive) {attack = 0.0f;} // makes a timer that only activates before the first frame

            if(alive) {animatePlayer(deltaTime, animation);}
            if(attack < 0.5f) {player->textureID = 10 + (int)(attack / 0.1f); player->velocity.x = 0.0f;} attack += deltaTime; // ticks down from deltaTime, every 0.15 seconds it ticks the animation

            if(hit) {
                for(auto& rect : rectangles) {
                    if(rect.identifier == 0) {continue;} // don't damage self
                    if(rect.canCollide) {continue;} // don't damage walls
                    if(((rect.position.x < player->position.x) != player->facingLeft) && !(player->collision == rect.identifier)) {continue;} // it's behind you
                    float distance = std::abs(glm::distance(player->position, rect.position));
                    if(distance < 0.3f || player->collision == rect.identifier) { // close enough to damage
                        rect.hp -= playerDamage; rect.hurtTime = 0.2f;
                        rect.velocity.x = player->position.x < rect.position.x ? 0.5f : -0.5f; // push away
                        rect.velocity.y = 0.25f;                                              // tiny hop
                        rect.grounded = false;
                    } // damage
                }
            }

            if(!alive) {player->textureID = 15; player->hitbox = glm::vec2(0.0f, 0.25f);} // dead
            for(auto& rect : rectangles) {
                rect.hurtTime -= deltaTime; // everyone's red fades
                if(rect.identifier != 0 && rect.grounded) {rect.velocity.x = 0.0f;} // stop on landing
            }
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
            entity->collision = 0;
            for(auto& rect : rectangles) {
                if(rect.identifier == identifier) {continue;}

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
                    if(!rect.canCollide) {entity->collision = rect.identifier; continue;} // record it, pass through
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
                        } else if(entity->velocity.y > 0.0f) { // bottom
                            entity->position.y = rectBottom - entityHalfY;
                            entity->velocity.y = 0.0f;
                        }
                    }
                }
            }
        }

        void physicsType(float deltaTime, GLFWwindow* window, int entityType) {
            for(auto& rect : rectangles) {
                if(rect.entityType != entityType) {continue;}
                physics(deltaTime, window, rect.identifier);
            }
        }

        void touchDamage(int identifier, int damage) {
            model* player = nullptr;
            model* enemy = nullptr;
            for(auto& rect : rectangles) {if(rect.identifier == 0) {player = &rect;} if(rect.identifier == identifier) {enemy = &rect;}}

            if(player && enemy) {
                if(player->collision == enemy->identifier && enemy->hp > 0 && player->hurtTime <= 0.0f && player->invulnerableTime <= 0.0f) {
                    player->velocity.x = player->position.x < enemy->position.x ? -0.5f : 0.5f; // 2x sideways
                    player->velocity.y = 0.25f;                                                  // tiny hop
                    player->grounded = false;
                    player->hurtTime = 0.2f; // seconds of red
                    player->invulnerableTime = 0.5f; // seconds of invulnerability  
                    player->hp -= damage;
                }
            }
        }

        void touchDamageType(int entityType, int damage) {
            model* player = nullptr;
            for(auto& rect : rectangles) {if(rect.identifier == 0) {player = &rect;}}
            if(player) {
                for(auto& rect : rectangles) {
                    if(rect.entityType != entityType) {continue;}
                    if(player->collision == rect.identifier && rect.hp > 0 && player->hurtTime <= 0.0f && player->invulnerableTime <= 0.0f) {
                        player->velocity.x = player->position.x < rect.position.x ? -0.5f : 0.5f; // 2x sideways
                        player->velocity.y = 0.25f;                                                  // tiny hop
                        player->grounded = false;
                        player->hurtTime = 0.2f; // seconds of red
                        player->invulnerableTime = 0.5f; // seconds of invulnerability
                        player->hp -= damage;
                    }
                }
            }
        }

        void drawHealthBar() {
            for(auto& rect : rectangles) {
                if(rect.identifier != 0 || rect.hp <= 0) continue; // only the living player
                glEnable(GL_SCISSOR_TEST);            // only paint inside a box
                glScissor(scrWidth/2 - 76, scrHeight/2 + 100, rect.hp * 1.5, 10);  // x, y, width, height in pixels
                glClearColor(1.0f, 0.0f, 0.0f, 1.0f); // red
                glClear(GL_COLOR_BUFFER_BIT);         // fill the box
                glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // back to black
                glDisable(GL_SCISSOR_TEST);
            }
        }

        void pursuitEnemy(int entityType, float deltaTime) {
            model* player = nullptr;
            for(auto& rect : rectangles) {
                if(rect.identifier == 0) {player = &rect; continue;}
                if(rect.entityType != entityType) {continue;}
                if(player && rect.grounded && player->hp > 0 && rect.hp > 0) {
                    float distance = std::abs(glm::distance(player->position, rect.position));
                    if(distance < 1.0f) { // only pursue if close enough
                        if(rect.position.x < player->position.x) {rect.velocity.x = 0.25f; rect.facingLeft = true;} // move right if behind player
                        if(rect.position.x > player->position.x) {rect.velocity.x = -0.25f; rect.facingLeft = false;} // move left if infront of player
                        animateSapling(rect.identifier, deltaTime);
                    } else {rect.textureID = 16;}
                }
            }
        }

        void animateSapling(int identifier, float deltaTime) {
            for(auto& rect : rectangles) {
                if(rect.identifier != identifier) {continue;}
                rect.animTime += deltaTime;                             // its own clock
                rect.textureID = 18 + (int)(rect.animTime / 0.15f) % 5; // loops 18 to 22
            }
        }

        void saveState() {
            backup = rectangles; // saves the current state of rectangles
        }

        void loadState() {
            rectangles = backup; // loads the saved state of rectangles
        }

    private:
        unsigned int VAO, VBO, EBO;
        int scrWidth;
        int scrHeight;
        int currentIdentifier = 0;
        int playerDamage = 10;
        struct model {
            // Manual
            glm::vec2 position;
            glm::vec2 size;
            unsigned int textureID;
            int identifier;
            glm::vec2 hitbox;
            bool canCollide;
            int hp = 100;
            int entityType = 0; // 0 = player, 1 = enemy, 2 = object

            // Automatic
            bool facingLeft = false;
            glm::vec2 velocity = glm::vec2(0.0f, 0.0f);
            bool grounded = false;
            int collision = 0;
            float hurtTime = 0.0f;
            float animTime = 0.0f;
            float invulnerableTime = 0.0f;
        };
        std::vector<model> rectangles;
        std::vector<model> backup;
};