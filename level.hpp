#pragma once
#include "character.hpp"
#include "objects.hpp"
#include <vector>
#include <string>

// Level class to support multiple levels
class Level {
public:
    Ground ground;
    std::vector<Platform> platforms;  // Multiple platforms
    std::vector<Enemy> enemies;       // Multiple enemies
    Color backgroundColor;
    int levelNumber;
    bool isCompleted;
    
    // Constructor for a level with multiple platforms and enemies
    Level(Vector2 groundPos, float groundW, float groundH,
          std::vector<Vector2> platformPositions, std::vector<float> platformWidths, std::vector<float> platformHeights,
          std::vector<Vector2> enemyPositions, std::vector<float> enemySpeeds, const char* enemySprite,
          Color bgColor, int level)
        : ground(groundPos, groundW, groundH),
          backgroundColor(bgColor),
          levelNumber(level),
          isCompleted(false)
    {
        // Create all platforms
        for (size_t i = 0; i < platformPositions.size(); i++) {
            platforms.push_back(Platform(
                platformPositions[i],
                platformWidths[i],
                platformHeights[i]
            ));
        }
        
        // Create all enemies
        for (size_t i = 0; i < enemyPositions.size(); i++) {
            enemies.push_back(Enemy(
                enemyPositions[i],
                enemySpeeds[i],
                enemySprite
            ));
        }
    }
    
    void Update(float deltaTime, Rectangle playerBounds) {
        // Update all enemies
        for (auto& enemy : enemies) {
            enemy.Update(deltaTime);
            
            // Have enemies try to attack if player is in range
            if (!enemy.isDead) {
                enemy.TryAttack(playerBounds, deltaTime);
            }
        }
        
        // Check if all enemies are defeated to complete the level
        isCompleted = true;
        for (const auto& enemy : enemies) {
            if (!enemy.isDead) {
                isCompleted = false;
                break;
            }
        }
    }
    
    void Draw() {
        ClearBackground(backgroundColor);
        ground.Draw();
        
        // Draw all platforms
        for (auto& platform : platforms) {
            platform.Draw();
        }
        
        // Draw all enemies
        for (auto& enemy : enemies) {
            enemy.Draw();
            if (!enemy.isDead) {
                enemy.DrawHealthBar();
            }
        }
        
        // Display level number
        DrawText(TextFormat("Level: %d", levelNumber), 10, 40, 20, BLACK);
        
        // Display completion message if level is completed
        if (isCompleted) {
            const char* message = "Level Complete! Press ENTER to continue";
            int textWidth = MeasureText(message, 30);
            DrawText(message, GetScreenWidth()/2 - textWidth/2, GetScreenHeight()/2, 30, GREEN);
        }
    }
    
    bool Completed() const {
        return isCompleted;
    }
};

// LevelManager to handle multiple levels and transitions
class LevelManager {
private:
    std::vector<Level> levels;
    int currentLevelIndex;
    bool gameCompleted;
    
public:
    LevelManager() : currentLevelIndex(0), gameCompleted(false) {
        // Create Level 1 - Basic level
        std::vector<Vector2> platforms1 = {{400, 250}};
        std::vector<float> platformWidths1 = {120};
        std::vector<float> platformHeights1 = {30};
        std::vector<Vector2> enemies1 = {{600, 400}};
        std::vector<float> enemySpeeds1 = {50.0f};
        
        levels.push_back(Level(
            {0, 400}, 800, 400,
            platforms1, platformWidths1, platformHeights1,
            enemies1, enemySpeeds1, "warrior spritesheet calciumtrice.png",
            BROWN, 1
        ));
        
        // Create Level 2 - More platforms, faster enemy
        std::vector<Vector2> platforms2 = {{200, 300}, {500, 200}, {300, 350}};
        std::vector<float> platformWidths2 = {100, 120, 80};
        std::vector<float> platformHeights2 = {20, 20, 20};
        std::vector<Vector2> enemies2 = {{600, 305},{500, 300}};
        std::vector<float> enemySpeeds2 = {60.0f,60.0f};
        
        levels.push_back(Level(
            {0, 400}, 800, 400,
            platforms2, platformWidths2, platformHeights2,
            enemies2, enemySpeeds2, "warrior spritesheet calciumtrice.png",
            DARKBLUE, 2
        ));
        
        // Create Level 3 - Complex platforms, multiple fast enemies
std::vector<Vector2> platforms3 = {
    {100, 350},
    {300, 300},
    {500, 250},
    {700, 200},
    {300, 100} // Top platform moved slightly left and raised
};

std::vector<float> platformWidths3 = {
    80, 80, 80, 80,
    200 // Make top platform much longer
};

std::vector<float> platformHeights3 = {
    20, 20, 20, 20, 20
};

// Adjusted enemy positions:
// First three still match lower platforms
// Last one goes on top platform (300, 100), so enemy Y = 100 - enemy height
std::vector<Vector2> enemies3 = {
    {100, 305},  // On platform at y=350
    {300, 255},  // On platform at y=300
    {600, 205},  // On platform at y=250
    {320, 55}    // New enemy on top platform at y=100 (100 - 45)
};

std::vector<float> enemySpeeds3 = {
    80.0f, 90.0f, 85.0f, 70.0f // Slightly slower speed on high platform
};

        levels.push_back(Level(
            {0, 400}, 800, 400,
            platforms3, platformWidths3, platformHeights3,
            enemies3, enemySpeeds3, "warrior spritesheet calciumtrice.png",
            DARKPURPLE, 3
        ));
    }
    
    void Update(float deltaTime, Character* player) {
        // Skip if game completed
        if (gameCompleted) return;
        
        // Update current level with player bounds for enemy attack detection
        Level& currentLevel = levels[currentLevelIndex];
        currentLevel.Update(deltaTime, player->GetBounds());
        
        // Check for level completion and advancement
        if (currentLevel.Completed() && IsKeyPressed(KEY_ENTER)) {
            AdvanceToNextLevel();
        }
    }
    
    void Draw() {
        if (gameCompleted) {
            ClearBackground(BROWN);
            const char* message = "Congratulations! You've completed all levels!";

            int textWidth = MeasureText(message, 30);
            DrawText(message, GetScreenWidth()/2 - textWidth/2, GetScreenHeight()/2, 30, BLACK);
            DrawText("Your journey does not end here my friend, the final mage is awaiting....", 50, 200, 20, BLACK);
            DrawText("Come back when you are ready, for now farewell...", 200, 250, 20, DARKGRAY);
            const char* restartMsg = "Press R to restart the game";
            int restartWidth = MeasureText(restartMsg, 20);
            DrawText(restartMsg, GetScreenWidth()/2 - restartWidth/2, GetScreenHeight()/2 + 50, 20, BLACK);
            return;
        }
        
        // Draw current level
        levels[currentLevelIndex].Draw();
    }
    
    void AdvanceToNextLevel() {
        currentLevelIndex++;
        if (currentLevelIndex >= levels.size()) {
            gameCompleted = true;
        }
    }
    
    Level& GetCurrentLevel() {
        return levels[currentLevelIndex];
    }
    
    // NEW METHOD: Get the current level index
    int GetCurrentLevelIndex() const {
        return currentLevelIndex;
    }
    
    bool IsGameCompleted() const {
        return gameCompleted;
    }
    
    void RestartGame() {
        currentLevelIndex = 0;
        gameCompleted = false;
        
        // Reset all levels
        for (auto& level : levels) {
            level.isCompleted = false;
            
            // Reset all enemies in each level
            for (auto& enemy : level.enemies) {
                enemy.health = 100;
                enemy.isDead = false;
                enemy.hasPlayedDeath = false;
                enemy.isVisible = true;
                enemy.deathFrame = 0;
                enemy.deathTime = 0.0f;
                enemy.isAttacking = false;
                enemy.attackTimer = enemy.attackCooldown;
                enemy.hasDealtDamage = false;
            }
        }
    }

    Level& GetLevel(int index) {
        return levels[index];
    }
};