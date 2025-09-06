#include "raylib.h"
#include "character.hpp"
#include "level.hpp" // This now includes our enhanced level system
#include "GameStats.hpp" // Include game stats system
#include <iostream>
#include <string>
using namespace std;

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Character Selection Screen");
    InitAudioDevice();

    SetTargetFPS(60);

    // Character pointers so we can create based on selection
    Character* player = nullptr;
    
    // Create level manager for multiple levels
    LevelManager levelManager;
   
    bool characterSelected = false;
    string selectedSprite;
    bool gameOver = false;
    
    // Game statistics tracker
    GameStats stats;
    
    // Name input state
    bool nameEntered = false;
    char nameInput[32] = "";
    int letterCount = 0;
    Rectangle textBox = { screenWidth/2 - 150, 350, 300, 50 };
    bool mouseOnText = false;
    int framesCounter = 0;
    bool introScreen = true;

    Sound introContinueSound = LoadSound("MENU A_Select.wav");
    Sound buttonContinueSound = LoadSound("MENU A - Back.wav");
    Music bgm = LoadMusicStream("bg.mp3"); 
    PlayMusicStream(bgm);
    


    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        
        BeginDrawing();

        if (introScreen) {
            ClearBackground(BROWN);
            DrawText("A War Between Two Powerful Forces", screenWidth/2 -300, 100, 35, BLACK);
            DrawText("The Warrior, strong and unwavering, seeks to dominate the land.", 100, 200, 20, DARKGRAY);
            DrawText("The Mage, mysterious and wise, fights to protect the balance.", 100, 230, 20, DARKGRAY);
            DrawText("For centuries, they have battled, but the end is nowhere in sight.", 100, 260, 20, DARKGRAY);
            DrawText("Who will rise victorious?", 100, 290, 20, DARKGRAY);
            DrawText("Press ENTER to continue...", screenWidth/2 - 150, 350, 20, DARKGRAY);
            
            if (IsKeyPressed(KEY_ENTER)) {
                PlaySound(introContinueSound);
                introScreen = false; // Exit intro screen and move to character selection screen
            }

            EndDrawing();
            continue;
        }

        
        // Name input screen
        if (!nameEntered) {
            ClearBackground(BROWN);
            DrawText("ENTER YOUR NAME:", screenWidth/2 - 150, 300, 30, BLACK);
            
            // Check if mouse is on the text box
            mouseOnText = CheckCollisionPointRec(GetMousePosition(), textBox);
            
            // Set current text box
            if (mouseOnText) {
                SetMouseCursor(MOUSE_CURSOR_IBEAM);
                
                // Get char pressed (unicode character) on the frame
                int key = GetCharPressed();
                
                // Check if more characters can fit
                if (key > 0 && letterCount < 30) {
                    nameInput[letterCount] = (char)key;
                    nameInput[letterCount + 1] = '\0'; // Add null terminator
                    letterCount++;
                }
                
                // Delete character
                if (IsKeyPressed(KEY_BACKSPACE) && letterCount > 0) {
                    letterCount--;
                    nameInput[letterCount] = '\0';
                }
            } else {
                SetMouseCursor(MOUSE_CURSOR_DEFAULT);
            }
            
            // Continue button
            if (letterCount > 0) {
                DrawText("Press ENTER to continue", screenWidth/2 - 150, 420, 20, BLACK);
                if (IsKeyPressed(KEY_ENTER)) {
                    PlaySound(buttonContinueSound);
                    stats.SetPlayerName(nameInput);
                    nameEntered = true;
                }
            }
            
            // Draw the text box
            DrawRectangleRec(textBox, LIGHTGRAY);
            DrawRectangleLinesEx(textBox, 2, mouseOnText ? RED : DARKGRAY);
            DrawText(nameInput, (int)textBox.x + 10, (int)textBox.y + 10, 30, BLACK);
            
            // Draw blinking cursor
            if (mouseOnText) {
                framesCounter++;
                if (framesCounter/30 % 2 == 0) {
                    DrawText("_", (int)textBox.x + 10 + MeasureText(nameInput, 30), (int)textBox.y + 10, 30, BLACK);
                }
            }
            
            EndDrawing();
            continue;
        }
        
        if (!characterSelected) {
            // Character selection screen
            ClearBackground(BROWN);
            DrawText("WELCOME TO WARRIORS VS MAGES", 80, 100, 35, BLACK);
            DrawText("A centuries old fight to determine which is stronger.", 130, 200, 20, DARKGRAY);
            DrawText("Let the battles begin!", 280, 250, 20, BLACK);
            DrawText("Press 'M' for Mage or 'W' for Warrior", 100, 300, 30, DARKGRAY);
            DrawText(TextFormat("Player: %s", stats.GetPlayerName().c_str()), 10, 70, 20, BLACK);

            if (IsKeyPressed(KEY_M)) {
                selectedSprite = "wizard spritesheet calciumtrice.png";
                PlaySound(introContinueSound);
                characterSelected = true;
                stats.StartLevel(); // Start timing the first level
            } else if (IsKeyPressed(KEY_W)) {
                selectedSprite = "warrior spritesheet calciumtrice.png";
                PlaySound(introContinueSound);
                characterSelected = true;
                stats.StartLevel(); // Start timing the first level
            }

            EndDrawing();
            continue;
        }

        UpdateMusicStream(bgm);  // Keeps the music playing


        // Create the player once when selected
        if (player == nullptr) {
            player = new Character({ 100, 400 }, 200.0f, selectedSprite.c_str(), 400.0f);
            player->groundY = player->position.y;
            
            // Set enemy sprite based on player selection
            const char* enemySprite;
            if (selectedSprite == "wizard spritesheet calciumtrice.png") {
                enemySprite = "warrior spritesheet calciumtrice.png";
            } else {
                enemySprite = "wizard spritesheet calciumtrice.png";
            }
            
            // Update the enemy sprites in all levels
            for (int i = 0; i < 3; i++) { // if you know there are only 3 levels
                Level& level = levelManager.GetLevel(i);
                for (auto& enemy : level.enemies) {
                    // Create new enemy with same position and speed but different sprite
                    Vector2 enemyPos = enemy.position;
                    float enemySpeed = enemy.speed;
                    enemy = Enemy(enemyPos, enemySpeed, enemySprite);
                    
                    // Fix enemy Y position to be on platform or ground level
                    if (i == 2) { // Level 3 has enemies on platforms
                        // Adjust position based on which enemy (assuming fixed order in level 3)
                        if (enemyPos.x < 200) { // First enemy on first platform
                            enemy.position.y = 350 - enemy.frameheight * enemy.scaleFactor;
                        } else if (enemyPos.x < 400) { // Second enemy on second platform
                            enemy.position.y = 300 - enemy.frameheight * enemy.scaleFactor;
                        } else { // Third enemy on third platform
                            enemy.position.y = 250 - enemy.frameheight * enemy.scaleFactor;
                        }
                    } else {
                        // Default ground level for other levels
                        enemy.position.y = player->groundY - enemy.frameheight * enemy.scaleFactor;
                    }
                }
            }
        }

        // Check for game over
        if (player->health <= 0) {
            gameOver = true;

            // Save stats when game is over
            if (!levelManager.IsGameCompleted()) {
                stats.SaveStats(levelManager.GetCurrentLevel().levelNumber, false);
            }
        }
        
        // Check for game restart
        if ((gameOver || levelManager.IsGameCompleted()) && IsKeyPressed(KEY_R)) {
            // Reset player
            player->health = 100;
            player->position = { 100, 400 };
            player->velocityY = 0;
            player->isJumping = false;
            
            // Reset levels
            levelManager.RestartGame();
            gameOver = false;
            
            // Reset timing for new game
            stats.StartLevel();
        }

        // Game over screen
        if (gameOver) {
            ClearBackground(RED);
            const char* message = "NO MOTIVATION! \n PRESS R TO REGAIN YOUR MOTIVATION...";
            int textWidth = MeasureText(message, 30);
            DrawText(message, screenWidth/2 - textWidth/2, screenHeight/2, 20, WHITE);
            
            // Display player stats
            DrawText(TextFormat("Player: %s", stats.GetPlayerName().c_str()), 
                    screenWidth/2 - 100, screenHeight/2 + 50, 20, WHITE);
            DrawText(TextFormat("Time Played: %.2f seconds", stats.GetTotalTimeElapsed()), 
                    screenWidth/2 - 150, screenHeight/2 + 80, 20, WHITE);
            
            EndDrawing();
            continue;
        }
        
        // Check if game is completed
        if (levelManager.IsGameCompleted()) {
            // Save stats when game is completed
            static bool statsSaved = false;
            if (!statsSaved) {
                stats.EndLevel(); // End timing on final level
                stats.SaveStats(3, true); // Save stats (assuming 3 levels total)
                statsSaved = true;
            }
            
            levelManager.Draw(); // This will draw the completion screen
            
            // Display player stats
            DrawText(TextFormat("Player: %s", stats.GetPlayerName().c_str()), 
                    screenWidth/2 - 100, screenHeight/2 + 80, 20, BLACK);
            DrawText(TextFormat("Total Time: %.2f seconds", stats.GetTotalTimeElapsed()), 
                    screenWidth/2 - 150, screenHeight/2 + 110, 20, BLACK);
            
            EndDrawing();
            continue;
        }

        // Get the current level
        Level& currentLevel = levelManager.GetCurrentLevel();
        
        // Update player using the new multi-platform, multi-enemy update method
        player->Update(deltaTime, currentLevel.ground, currentLevel.platforms, currentLevel.enemies);
        
        // Check if level has been completed and a new level is starting
        static int lastLevelIndex = 0;
        int currentLevelIndex = levelManager.GetCurrentLevelIndex();
        if (currentLevelIndex != lastLevelIndex) {
            stats.EndLevel(); // End timing for previous level
            stats.StartLevel(); // Start timing for new level
            lastLevelIndex = currentLevelIndex;
        }
        
        // Update level manager (handles level completion and switching)
        levelManager.Update(deltaTime, player);
        
        // Handle boundary constraints
        if (player->position.x < 0) player->position.x = 0;
        if (player->position.x > screenWidth - player->framewidth * player->scaleFactor)
            player->position.x = screenWidth - player->framewidth * player->scaleFactor;

        // Draw everything
        levelManager.Draw();
        player->Draw();
        player->DrawHealthBar();
        
        // Display controls and stats
        DrawText("Use A D to move, SPACE to jump, F to attack", 10, 10, 20, BLACK);
      
        DrawText(TextFormat("Time: %.2f", stats.GetCurrentLevelTime()), 10, 70, 20, BLACK);

        EndDrawing();
    }

    // Cleanup
    if (player != nullptr) {
        player->Unload();
    }
     UnloadMusicStream(bgm);
    CloseWindow();
    return 0;
}