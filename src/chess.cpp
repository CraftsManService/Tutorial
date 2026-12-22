#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "shader.hpp"
#include "chess.hpp"

bool click(GLFWwindow* window);
glm::vec2 cursorPos(GLFWwindow* window);
glm::vec2 cursorTile(GLFWwindow* window, glm::vec2 cursorPos);
void move(Rectangle &rectangle, GLFWwindow* window);

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(800, 800, "Chess", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);

    Shader shader("../src/piece.vs", "../src/piece.fs");
    Rectangle pieces(glm::vec2(800, 800));

    const char* files[16] = {
        "../src/images/wp.png", "../src/images/wr.png", "../src/images/wn.png", "../src/images/wb.png", "../src/images/wq.png", "../src/images/wk.png",
        "../src/images/bp.png", "../src/images/br.png", "../src/images/bn.png", "../src/images/bb.png", "../src/images/bq.png", "../src/images/bk.png",
        "../src/images/light.png", "../src/images/dark.png", "../src/images/yellow.png", "../src/images/red.png"
    };
    unsigned int tex[16];
    stbi_set_flip_vertically_on_load(true);

    for (int i = 0; i < 16; i++) {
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
        move(pieces, window);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

bool click(GLFWwindow* window) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        return true;
    }
    return false;
}

glm::vec2 cursorPos(GLFWwindow* window) {
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    glm::vec2 cursorPos(static_cast<float>(xpos), static_cast<float>(ypos));
    
    return cursorPos;
}

glm::vec2 cursorTile(GLFWwindow* window, glm::vec2 cursorPos) {
    int width, height;
    glfwGetWindowSize(window, &width, &height); // Gets width and height

    // Tile Size
    float tileWidth = width / 8.0f;
    float tileHeight = height / 8.0f;

    int col = static_cast<int>(cursorPos.x / tileWidth) + 1; // see how many tiles are to the left of the cursor and adding one
    int row = static_cast<int>((height - cursorPos.y) / tileHeight) + 1; // see how many tiles are below the cursor and adding one, first subtract to flip coords

    glm::vec2 index(col, row);
    return index;
}

void move(Rectangle &rectangle, GLFWwindow* window) {
    static bool firstClick = false;
    static bool wasClicked = false;
    static bool whiteTurn = true;
    static glm::vec2 firstTile(0.0f, 0.0f);

    bool isClicked = click(window);

    if(isClicked && !wasClicked) {
        if(firstClick == false) {firstTile = cursorTile(window, cursorPos(window));}

        glm::vec2 tile = cursorTile(window, cursorPos(window));
        int piece = rectangle.checkPiece(tile);

        bool isWhitePiece = (piece >= 1 && piece <= 6);
        bool isBlackPiece = (piece >= 7 && piece <= 12);

        bool rightTurn = (whiteTurn && piece >= 1 && piece <= 6) || (!whiteTurn && piece >= 7 && piece <= 12);

        if(firstClick == false) {
            if(piece != 0 && rightTurn) {
                firstClick = true;
                rectangle.setTile(firstTile, 15); // sets tile to yellow
            }
        } else {
            rectangle.setTile(firstTile, (static_cast<int>(firstTile.x + firstTile.y) % 2 == 0) ? 14 : 13); // resets tile back to normal

            if(tile != firstTile && !rightTurn && rectangle.legalMove(firstTile, tile)) {
                rectangle.move(firstTile, tile);
                rectangle.safeKing(whiteTurn); // clears old red
                whiteTurn = !whiteTurn;
                firstClick = false;
                rectangle.safeKing(whiteTurn); // puts back red if not moved king after yellow
            } else if(tile != firstTile && rightTurn) {
                firstTile = tile;
                rectangle.setTile(firstTile, 15); // sets tile to yellow
            } else {
                firstClick = false;
            }
        }
    }
    wasClicked = isClicked;
}