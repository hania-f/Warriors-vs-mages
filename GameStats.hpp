#pragma once
#include <string>
#include <vector>
#include <fstream>
#include "raylib.h"

// Structure to hold player statistics
struct PlayerStats {
    std::string playerName;
    float timeElapsed;
    int levelReached;
    bool gameCompleted;
};

class GameStats {
private:
    std::string playerName;
    float totalTimeElapsed;
    float levelStartTime;
    std::vector<float> levelTimes;
    const char* saveFilePath = "game_stats.txt";

public:
    GameStats() : playerName(""), totalTimeElapsed(0.0f), levelStartTime(0.0f) {}

    void SetPlayerName(const std::string& name) {
        playerName = name;
    }

    std::string GetPlayerName() const {
        return playerName;
    }

    void StartLevel() {
        levelStartTime = GetTime();
    }

    void EndLevel() {
        float levelTime = GetTime() - levelStartTime;
        levelTimes.push_back(levelTime);
        totalTimeElapsed += levelTime;
    }

    float GetTotalTimeElapsed() const {
        return totalTimeElapsed;
    }

    float GetCurrentLevelTime() const {
        return GetTime() - levelStartTime;
    }

    void SaveStats(int levelReached, bool gameCompleted) {
        // Create and open a file for appending
        std::ofstream statsFile(saveFilePath, std::ios::app);
        
        if (statsFile.is_open()) {
            statsFile << "Player: " << playerName << "\n";
            statsFile << "Total Time: " << totalTimeElapsed << " seconds\n";
            statsFile << "Level Reached: " << levelReached << "\n";
            statsFile << "Game Completed: " << (gameCompleted ? "Yes" : "No") << "\n";
            
            // Save individual level times
            statsFile << "Level Times:\n";
            for (size_t i = 0; i < levelTimes.size(); i++) {
                statsFile << "  Level " << (i + 1) << ": " << levelTimes[i] << " seconds\n";
            }
            statsFile << "-----------------------------------\n";
            statsFile.close();
        }
    }
};