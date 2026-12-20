#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "shader.hpp"
#include "chess.hpp"

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(800, 800, "Chess", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);

    Shader shader("../src/piece.vs", "../src/piece.fs");
    Rectangle pieces(glm::vec2(800, 800));

    const char* files[14] = {
        "../src/images/wp.png", "../src/images/wr.png", "../src/images/wn.png", "../src/images/wb.png", "../src/images/wq.png", "../src/images/wk.png",
        "../src/images/bp.png", "../src/images/br.png", "../src/images/bn.png", "../src/images/bb.png", "../src/images/bq.png", "../src/images/bk.png",
        "../src/images/light.png", "../src/images/dark.png"
    };
    unsigned int tex[14];
    stbi_set_flip_vertically_on_load(true);

    for (int i = 0; i < 14; i++) {
        glGenTextures(1, &tex[i]); // Puts 1 texture ID into the slot
        glBindTexture(GL_TEXTURE_2D, tex[i]); // Activates that texture ID
        int w, h, ch; // Width, Height, Color Channel
        unsigned char* data = stbi_load(files[i], &w, &h, &ch, 4); // Forces 4 channels onto the loaded image
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data); // Uploads raw pixel bytes to GPU
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Smooth Filtering while scaling image down
        stbi_image_free(data);
    }

    for (int r = 0; r < 8; r++) { // just makes the board one square at a time
        for (int c = 0; c < 8; c++) {
            pieces.Rect(glm::vec2(-0.875f + c * 0.25f, 0.875f - r * 0.25f), glm::vec2(0.125f, 0.125f), tex[12 + (r + c) % 2]);
        }
    }

    int backRank[8] = {1, 2, 3, 4, 5, 3, 2, 1}; // Rook(1), Knight(2), Bishop(3), Queen(4), King(5)
    for (int c = 0; c < 8; c++) {
        pieces.Rect(glm::vec2(-0.875f + c * 0.25f,  0.875f), glm::vec2(0.12f, 0.12f), tex[6 + backRank[c]]); // Black Backrank
        pieces.Rect(glm::vec2(-0.875f + c * 0.25f,  0.625f), glm::vec2(0.12f, 0.12f), tex[6]); // Black Pawns
        pieces.Rect(glm::vec2(-0.875f + c * 0.25f, -0.625f), glm::vec2(0.12f, 0.12f), tex[0]); // White Pawns
        pieces.Rect(glm::vec2(-0.875f + c * 0.25f, -0.875f), glm::vec2(0.12f, 0.12f), tex[backRank[c]]); // White Backrank
    }

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        pieces.Draw(shader);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}