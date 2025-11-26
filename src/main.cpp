#include "raylib.h"
#include <string>
#include <vector>
#include <algorithm>

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    const int arraySize = 10;

    InitWindow(screenWidth, screenHeight, "Array Manipulator");
    SetTargetFPS(60);

    int array[arraySize] = { 0 };
    int selectedIndex = 0;
    std::string inputText = "";
    bool inputActive = false;
    std::vector<int> searchHighlights;
    int lastSelected = selectedIndex;

    // UI elements
    Rectangle inputBox = { 200, 400, 200, 40 };
    Rectangle indexPlusButton = { 450, 400, 40, 40 };
    Rectangle indexMinusButton = { 500, 400, 40, 40 };
    Rectangle insertButton = { 200, 450, 100, 40 };
    Rectangle deleteButton = { 310, 450, 100, 40 };
    Rectangle searchButton = { 420, 450, 100, 40 };

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        // Handle mouse clicks
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mousePos, inputBox)) {
                inputActive = true;
            }
            else {
                inputActive = false;
            }

            if (CheckCollisionPointRec(mousePos, indexPlusButton)) {
                selectedIndex = (selectedIndex + 1) % arraySize;
            }
            else if (CheckCollisionPointRec(mousePos, indexMinusButton)) {
                selectedIndex = (selectedIndex - 1 + arraySize) % arraySize;
            }
            else if (CheckCollisionPointRec(mousePos, insertButton)) {
                if (!inputText.empty()) {
                    try {
                        int val = std::stoi(inputText);
                        array[selectedIndex] = val;
                    }
                    catch (...) {
                        // Invalid input, do nothing
                    }
                }
            }
            else if (CheckCollisionPointRec(mousePos, deleteButton)) {
                array[selectedIndex] = 0;
            }
            else if (CheckCollisionPointRec(mousePos, searchButton)) {
                searchHighlights.clear();
                if (!inputText.empty()) {
                    try {
                        int target = std::stoi(inputText);
                        for (int i = 0; i < arraySize; i++) {
                            if (array[i] == target) {
                                searchHighlights.push_back(i);
                            }
                        }
                    }
                    catch (...) {
                        // Invalid input, do nothing
                    }
                }
            }
        }

        // Handle text input
        if (inputActive) {
            int key = GetCharPressed();
            while (key > 0) {
                if (key == '-' && inputText.empty()) {
                    inputText += (char)key;
                }
                else if ((key >= '0' && key <= '9') && inputText.length() < 10) {
                    inputText += (char)key;
                }
                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && !inputText.empty()) {
                inputText.pop_back();
            }
        }

        // Handle arrow key navigation
        if (IsKeyPressed(KEY_RIGHT)) {
            selectedIndex = (selectedIndex + 1) % arraySize;
        }
        else if (IsKeyPressed(KEY_LEFT)) {
            selectedIndex = (selectedIndex - 1 + arraySize) % arraySize;
        }

        // Clear search highlights if selection changes
        if (selectedIndex != lastSelected) {
            searchHighlights.clear();
            lastSelected = selectedIndex;
        }

        // Drawing
        BeginDrawing();
        ClearBackground(Color{ 25, 25, 35, 255 }); // Dark background

        // Draw array size
        DrawText(TextFormat("Array Size: %d", arraySize), 100, 100, 20, WHITE);

        // Draw array elements
        for (int i = 0; i < arraySize; i++) {
            int x = 100 + i * 60;
            int y = 200;
            int width = 50;
            int height = 50;

            Color borderColor = Color{ 255, 255, 255, 200 };
            float borderThickness = 1.0f;
            Color fillColor = { 0, 0, 0, 0 };

            if (i == selectedIndex) {
                borderColor = YELLOW;
                borderThickness = 3.0f;
            }

            auto it = std::find(searchHighlights.begin(), searchHighlights.end(), i);
            if (it != searchHighlights.end()) {
                fillColor = Fade(RED, 0.5f);
            }

            if (fillColor.a > 0) {
                DrawRectangleRec(Rectangle{ (float)x, (float)y, (float)width, (float)height }, fillColor);
            }

            DrawRectangleLinesEx(Rectangle{ (float)x, (float)y, (float)width, (float)height }, borderThickness, borderColor);

            // Draw index
            DrawText(TextFormat("%d", i), x + 20, y - 30, 20, Color{ 200, 200, 200, 255 });

            // Draw value
            DrawText(TextFormat("%d", array[i]), x + 15, y + 15, 20, WHITE);
        }

        // Draw input box
        DrawRectangleRec(inputBox, LIGHTGRAY);
        DrawRectangleLinesEx(inputBox, 2.0f, inputActive ? BLUE : GRAY);
        DrawText(inputText.c_str(), inputBox.x + 10, inputBox.y + 10, 20, BLACK);
        if (inputActive && ((int)(GetTime() * 2) % 2 == 0)) {
            float cursorX = inputBox.x + 10 + MeasureText(inputText.c_str(), 20);
            DrawLine(cursorX, inputBox.y + 5, cursorX, inputBox.y + 35, BLACK);
        }
        DrawText("Value:", inputBox.x - 60, inputBox.y + 10, 20, WHITE);

        // Draw index navigation buttons
        bool indexPlusHovered = CheckCollisionPointRec(mousePos, indexPlusButton);
        DrawRectangleRec(indexPlusButton, indexPlusHovered ? SKYBLUE : BLUE);
        DrawText("+", indexPlusButton.x + 15, indexPlusButton.y + 10, 20, WHITE);

        bool indexMinusHovered = CheckCollisionPointRec(mousePos, indexMinusButton);
        DrawRectangleRec(indexMinusButton, indexMinusHovered ? SKYBLUE : BLUE);
        DrawText("-", indexMinusButton.x + 15, indexMinusButton.y + 10, 20, WHITE);

        DrawText("Index:", indexMinusButton.x - 60, indexMinusButton.y + 10, 20, WHITE);

        // Draw operation buttons
        bool insertHovered = CheckCollisionPointRec(mousePos, insertButton);
        DrawRectangleRec(insertButton, insertHovered ? LIME : GREEN);
        DrawText("Insert", insertButton.x + 10, insertButton.y + 10, 20, WHITE);

        bool deleteHovered = CheckCollisionPointRec(mousePos, deleteButton);
        DrawRectangleRec(deleteButton, deleteHovered ? MAROON : RED);
        DrawText("Delete", deleteButton.x + 10, deleteButton.y + 10, 20, WHITE);

        bool searchHovered = CheckCollisionPointRec(mousePos, searchButton);
        DrawRectangleRec(searchButton, searchHovered ? VIOLET : PURPLE);
        DrawText("Search", searchButton.x + 10, searchButton.y + 10, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}