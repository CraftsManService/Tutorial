#ifndef CHESS_HPP
#define CHESS_HPP
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>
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

        int checkPiece(glm::vec2 index) {
            const float epilson = 0.001f;

            float col = index.x;
            float row = index.y;

            float x = -1.125 + (col * 0.25f); // adds an initial offset and adds 0.25f per tile
            float y = -1.125 + (row * 0.25f); // adds an initial offset and adds 0.25f per tile

            for(auto& rect : rectangles) {
                if (rect.textureID >= 13) {
                    continue;
                }

                if(rect.position.x <= x + epilson && rect.position.x >= x - epilson) {
                    if(rect.position.y <= y + epilson && rect.position.y >= y - epilson) {
                        return rect.textureID;
                    }
                }
            }
            return 0;
        }

        void move(glm::vec2 index, glm::vec2 position) {
            const float epilson = 0.001f;

            float col = index.x;
            float row = index.y;

            float x = -1.125 + (col * 0.25f); // adds an initial offset and adds 0.25f per tile
            float y = -1.125 + (row * 0.25f); // adds an initial offset and adds 0.25f per tile

            float newX = -1.125 + (position.x * 0.25f);
            float newY = -1.125 + (position.y * 0.25f);

            for(int i = 0; i < rectangles.size(); i++) {
                if (rectangles[i].textureID >= 13) {
                    continue;
                }

                if(rectangles[i].position.x <= newX + epilson && rectangles[i].position.x >= newX - epilson) {
                    if(rectangles[i].position.y <= newY + epilson && rectangles[i].position.y >= newY - epilson) {
                        rectangles.erase(rectangles.begin() + i);
                        i--;
                        continue;
                    }
                }

                if(rectangles[i].position.x <= x + epilson && rectangles[i].position.x >= x - epilson) {
                    if(rectangles[i].position.y <= y + epilson && rectangles[i].position.y >= y - epilson) {
                        rectangles[i].position = glm::vec2(newX, newY);
                    }
                }
            }
        }

        bool isPathClear(glm::vec2 from, glm::vec2 to) {
            int stepX = (to.x > from.x) ? 1 : (to.x < from.x ? -1 : 0); // Sees how far away the destination is and sets the step to move in that direction
            int stepY = (to.y > from.y) ? 1 : (to.y < from.y ? -1 : 0);

            glm::vec2 curr(from.x + stepX, from.y + stepY); // Adds the first step to current pos
            while (curr != to) { // till we reach the destination
                if (checkPiece(curr) != 0) return false; // If theres a piece in the way, return false
                curr.x += stepX; // adds another step
                curr.y += stepY; // adds another step
            }
            return true;
        }

        bool isLegalMove(glm::vec2 from, glm::vec2 to, bool attackOnly = false) {
            int piece = checkPiece(from); // Checking current piece
            int target = checkPiece(to); // Checking target piece

            int dx = static_cast<int>(to.x - from.x); // Distance for x, if negative, is below
            int dy = static_cast<int>(to.y - from.y); // Distance for x, if negative, is below
            int adx = std::abs(dx); // Raw Distance, no negative
            int ady = std::abs(dy); // Raw Distance, no negative

            // White Pawn (1)
            if (piece == 1) {
                if (attackOnly) return (adx == 1 && dy == 1); // Pawns always threaten diagonals
                if (dx == 0 && dy == 1 && target == 0) return true; // No piece in front, moves once
                if (dx == 0 && dy == 2 && from.y == 2 && target == 0 && checkPiece(glm::vec2(from.x, 3)) == 0) return true; // No Pieces in front, moves twice
                if (adx == 1 && dy == 1 && target >= 7 && target <= 12) return true; // Target is black pieces, and is diagnal, takes piece
                return false; // Not legal
            }
            // Black Pawn (7)
            if (piece == 7) {
                if (attackOnly) return (adx == 1 && dy == -1); // Pawns always threaten diagonals
                if (dx == 0 && dy == -1 && target == 0) return true; // No piece in front, moves once
                if (dx == 0 && dy == -2 && from.y == 7 && target == 0 && checkPiece(glm::vec2(from.x, 6)) == 0) return true; // No Pieces in front, moves twice
                if (adx == 1 && dy == -1 && target >= 1 && target <= 6) return true; // Target is white pieces, and is diagnal, takes piece
                return false; // Not legal
            }
            // Rook (2, 8)
            if (piece == 2 || piece == 8) {
                return (dx == 0 || dy == 0) && isPathClear(from, to); // Moving once, or path is clear
            }
            // Knight (3, 9)
            if (piece == 3 || piece == 9) {
                return (adx == 2 && ady == 1) || (adx == 1 && ady == 2); // Moves twice in a direction then once adjacently
            }
            // Bishop (4, 10)
            if (piece == 4 || piece == 10) {
                return (adx == ady) && isPathClear(from, to); // Moving Equally Diagnal
            }
            // Queen (5, 11)
            if (piece == 5 || piece == 11) {
                return (dx == 0 || dy == 0 || adx == ady) && isPathClear(from, to); // Moves Moves only one direction if its clear
            }
            // King (6, 12)
            if (piece == 6 || piece == 12) {
                return adx <= 1 && ady <= 1; // Moves once anywhere
            }

            return false; // Not a real piece
        }

        glm::vec2 gridPos(glm::vec2 pos) {
            float col = std::round((pos.x + 1.125f) / 0.25f);
            float row = std::round((pos.y + 1.125f) / 0.25f);
            return glm::vec2(col, row);
        }

        bool friendlyPiece(unsigned int id, bool isWhite) {
            if(isWhite) {return (1 <= id && id <= 6);} else
            {return (7 <= id && id <= 12);}
        }

        bool safeSquare(glm::vec2 position, bool isWhite) {
            for(auto& piece : rectangles) {
                if (piece.textureID >= 13) continue;

                bool friendly = friendlyPiece(piece.textureID, isWhite);
                bool danger = false;

                if(friendly == false) {danger = isLegalMove(gridPos(piece.position), position, true);}
                if(danger) {return false;}
            }
            return true;
        }

        bool safeKing(bool isWhite) {
            unsigned int king = isWhite ? 6 : 12;
            glm::vec2 kingPos(0.0f, 0.0f);
            for(auto& piece : rectangles) {
                if(piece.textureID == king) {
                    kingPos = gridPos(piece.position);
                    if(safeSquare(kingPos, isWhite)) {
                        setTile(kingPos, (static_cast<int>(kingPos.x + kingPos.y) % 2 == 0) ? 14 : 13);
                        return true;
                    }
                }
            }
            setTile(kingPos, 16);
            return false;
        }

        bool legalMove(glm::vec2 from, glm::vec2 to) {
            int piece = checkPiece(from); // Identifies Piece
            if (piece == 0 || piece >= 13) return false; // If isn't a real piece

            if (!isLegalMove(from, to)) return false;

            bool isWhite = (piece >= 1 && piece <= 6);

            // Save current board state, test the move, then restore
            std::vector<Piece> backup = rectangles;
            move(from, to);
            bool kingIsSafe = safeKing(isWhite);
            rectangles = backup;

            return kingIsSafe;
        }

        void setTile(glm::vec2 index, unsigned int texID) {
            float x = -1.125f + (index.x * 0.25f); // converts tile to screen coords
            float y = -1.125f + (index.y * 0.25f); // Same thing

            for (auto& rect : rectangles) {
                if (rect.textureID >= 13 && // goes through tiles to find matching position
                    std::abs(rect.position.x - x) <= 0.001f && // epsilon
                    std::abs(rect.position.y - y) <= 0.001f) { // epsilon
                    rect.textureID = texID; // changes tile
                    return;
                }
            }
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