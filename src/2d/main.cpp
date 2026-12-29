#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <vector>
#include "../shader.hpp"
#include "stb_image.h"
#include "helper.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(768, 768, "2d", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);

    Shader shader("../src/2d/shader.vs", "../src/2d/shader.fs");
    Camera2D camera(2.0f, 2.0f);
    engine2D engine(window);


    const char* files[22] = {
        "../src/images/idle1.png", "../src/images/idle2.png", "../src/images/idle3.png", "../src/images/idle4.png",
        "../src/images/walk1.png", "../src/images/walk2.png", "../src/images/walk3.png", "../src/images/walk4.png",
        "../src/images/dirt_platform3.png", "../src/images/attack1.png", "../src/images/attack2.png", "../src/images/attack3.png", "../src/images/attack4.png",
        "../src/images/attack5.png", "../src/images/dead1.png", "../src/images/sapling/sapling_idle1.png", "../src/images/dirt_platform1-middle.png",
        "../src/images/sapling/sapling_walk1.png", "../src/images/sapling/sapling_walk2.png", "../src/images/sapling/sapling_walk3.png", "../src/images/sapling/sapling_walk4.png",
        "../src/images/sapling/sapling_walk5.png"
    };
    unsigned int tex[22];
    stbi_set_flip_vertically_on_load(true);

    for (int i = 0; i < 22; i++) {
        glGenTextures(1, &tex[i]); // Puts 1 texture ID into the slot
        glBindTexture(GL_TEXTURE_2D, tex[i]); // Activates that texture ID
        int w, h, ch; // Width, Height, Color Channel
        unsigned char* data = stbi_load(files[i], &w, &h, &ch, 4); // Forces 4 channels onto the loaded image
        if (!data) std::cout << "Failed to load: " << files[i] << std::endl;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data); // Uploads raw pixel bytes to GPU
        // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Smooth Filtering while scaling image down
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // used when the image is shrunk
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // used when the image is enlarged
        stbi_image_free(data);
    }

    // player
    engine.rect(glm::vec2(0.0f, 0.0f), glm::vec2(0.2f, 0.2f), 1, glm::vec2(0.4f, 0.5f), false); // player -- identifier: 0

    // enemies
    // engine.rect(glm::vec2(0.25f, 0.0f), glm::vec2(0.2f, 0.2f), 16, glm::vec2(0.4f, 0.75f), false, 20); // sapling -- identifier: 1
    for(int i = 0; i < 7; i++) {
        engine.rect(glm::vec2(-0.5f + 0.75f * i, 0.0f), glm::vec2(0.2f, 0.2f), 16, glm::vec2(0.4f, 0.75f), false, 20, 1); // sapling -- identifier: 1
    }

    // objects
    // engine.rect(glm::vec2(0.0f, -0.3f), glm::vec2(0.31875f, 0.125f), 9); // floor -- identifier: 2
    for(int i = 0; i < 45; i++) {
        engine.rect(glm::vec2(0.176f * i - 2, -0.3f), glm::vec2(0.088f, 0.104f), 17, glm::vec2(1.0f, 1.0f), true, 100, 2); // floor -- identifier: 2
    }

    engine.saveState(); // saves the initial state of the game

    float deltaTime = 0.0f;
    float lastFrame = static_cast<float>(glfwGetTime());
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClear(GL_COLOR_BUFFER_BIT);

        //render
        engine.draw(shader, camera);
        engine.input(deltaTime, window, camera); // player input

        engine.pursuitEnemy(1, deltaTime); // sapling pursuit player

        engine.touchDamageType(1, 10); // player touching sapling damage

        engine.drawHealthBar(); // draws health bar

        engine.physicsType(deltaTime, window, 1); // sapling physics

        if(glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {engine.loadState();} // resets game state

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}