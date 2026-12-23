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
    GLFWwindow* window = glfwCreateWindow(800, 800, "Chess", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);

    Shader shader("../src/2d/shader.vs", "../src/2d/shader.fs");
    engine2D engine(window);


    const char* files[4] = {
        "../src/images/idle1.png", "../src/images/idle2.png", "../src/images/idle3.png", "../src/images/idle4.png",
    };
    unsigned int tex[4];
    stbi_set_flip_vertically_on_load(true);

    for (int i = 0; i < 4; i++) {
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


    engine.rect(glm::vec2(0.0f, 0.0f), glm::vec2(0.2f, 0.2f), 1);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        //render
        engine.draw(shader);
        engine.animatePlayer();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}