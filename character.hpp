#pragma once
#include "objects.hpp"
#include <vector>


class Entity{
    public:
    float speed;// Movement speed (pixels per second)
    Texture2D sprite;  //texture sprite
    Vector2 position;
    int framewidth;
    int frameheight;
    int currentframe;
    float animationspeed;
    float timeSinceLastFrame;
    float scaleFactor = 3.0f;
    int health = 100;


    Entity(Vector2 startPos, float moveSpeed, const char* path)
    : position(startPos), speed(moveSpeed),currentframe(0),animationspeed(0.1f), timeSinceLastFrame(0.0f) {
        sprite = LoadTexture(path);
        framewidth=sprite.width /10;
        frameheight=sprite.height /10;
    }

    virtual void Draw()=0;

    void DrawHealthBar() {
        float barWidth = 100;
        float barHeight = 10;
        float healthPercent = (float)health / 100.0f;
    
        Vector2 barPos = { position.x, position.y - 20 };
    
        DrawRectangle(barPos.x, barPos.y, barWidth, barHeight, DARKGRAY);
        DrawRectangle(barPos.x, barPos.y, barWidth * healthPercent, barHeight, (healthPercent > 0.3f) ? GREEN : RED);
        DrawRectangleLines(barPos.x, barPos.y, barWidth, barHeight, BLACK);
    }
    
};

class Enemy: public Entity{
    public:
        int direction = 1; // 1 for right, -1 for left
        bool isMoving = true;

        bool isDead = false;
        int deathRow = 9;             // Use row 7 for death animation (adjust if needed)
        int deathFrame = 0;           // Track which death frame we're on
        float deathAnimSpeed = 0.15f;
        float deathTime = 0.0f;
        bool hasPlayedDeath = false;  // Stops looping the death animation
        bool isVisible = true;

        // New attack properties
        bool isAttacking = false;
        float attackCooldown = 2.0f;  // 2 second cooldown between attacks
        float attackTimer = 0.0f;     // Track time since last attack
        int attackRow = 3;            // Same row as character attack animation
        int attackDamage = 5;         // Damage per attack
        bool hasDealtDamage = false;  // Track if damage has been dealt in current attack
        Rectangle attackRange = {0}; // Range where enemy can attack
        Sound dead = LoadSound("death.wav");
        
        Enemy(Vector2 startPos, float moveSpeed, const char* path)
        : Entity(startPos, moveSpeed, path) {
            direction = 1; // Default direction to move right
            isMoving = true;
            attackTimer = attackCooldown; // Start with cooldown ready
        }

        // Update function to handle enemy movement and behavior
        void Update(float deltaTime) {

            if (health <= 0) {
                isDead = true;
            }
        
            if (isDead) {
                if (!hasPlayedDeath) {
                    deathTime += deltaTime;
                    if (deathTime >= deathAnimSpeed) {
                        deathTime = 0.0f;
                        deathFrame++;
                        if (deathFrame >= 10) {
                            deathFrame = 9; // Stop on last frame
                            hasPlayedDeath = true;
                            PlaySound(dead);
                            isVisible = false;
                        }
                    }
                }
                return; // Don't move or animate if dead
            }
            
            // Update attack timer
            if (attackTimer > 0) {
                attackTimer -= deltaTime;
            }
            
            // Handle attack state
            if (isAttacking) {
                // Update attack animation
                timeSinceLastFrame += deltaTime;
                if (timeSinceLastFrame >= animationspeed) {
                    timeSinceLastFrame = 0.0f;
                    currentframe++;
                    
                    // End attack when animation completes
                    if (currentframe >= 10) {
                        isAttacking = false;
                        currentframe = 0;
                        // We don't reset hasDealtDamage here as we need to check it in DealDamageToPlayer
                    }
                }
                
                return; // Don't move while attacking
            }
            
            // Move the enemy in a simple left-right motion
            position.x += speed * direction * deltaTime;
            
            // Change direction when hitting the edges
            if (position.x <= 50 || position.x >= GetScreenWidth() - 50 - framewidth * scaleFactor) {
                direction = -direction; // Reverse direction
            }
    
            // Update the enemy's walking animation
            timeSinceLastFrame += deltaTime;
            if (timeSinceLastFrame >= animationspeed) {
                timeSinceLastFrame = 0.0f;
                currentframe++;
                if (currentframe >= 10) currentframe = 0;  // Loop back to the first frame
            }
            
            // Update attack range
            float attackWidth = framewidth * scaleFactor * 1.2f; // Slightly larger than enemy
            attackRange = {
                position.x - (direction < 0 ? attackWidth : 0), // Position based on direction
                position.y,
                attackWidth,
                frameheight * scaleFactor
            };
        }

        // Check if player is in attack range and attack if possible
        bool TryAttack(Rectangle playerBounds, float deltaTime) {
            if (isDead || isAttacking || attackTimer > 0) return false;
            
            // Check if player is in attack range
            if (CheckCollisionRecs(attackRange, playerBounds)) {
                isAttacking = true;
                attackTimer = attackCooldown;
                currentframe = 0; // Reset animation frame
                hasDealtDamage = false; // Reset damage flag when starting a new attack
                return true;
            }
            
            return false;
        }
        
        // Apply damage to player (call this when checking collision with player)
        bool DealDamageToPlayer() {
            // Only deal damage when the attack animation completes
            if (isAttacking && !hasDealtDamage && currentframe >= 9) { // Last frame of animation
                hasDealtDamage = true;
                return true;
            }
            return false;
        }

        // Draw the enemy on the screen
        void Draw() override {
    if (!isVisible) return; // Don't draw if invisible
    
    Rectangle sourceRec;
    if (isDead) {
        sourceRec = {
            (float)(framewidth * deathFrame),
            (float)(frameheight * deathRow),
            (float)framewidth,
            (float)frameheight
        };
    } else if (isAttacking) {
        sourceRec = {
            (float)(framewidth * currentframe),
            (float)(frameheight * attackRow),  // attack row
            (float)framewidth,
            (float)frameheight
        };
    } else {
        sourceRec = {
            (float)(framewidth * currentframe),
            (float)(frameheight * 2),  // walking row
            (float)framewidth,
            (float)frameheight
        };
    }

    // If moving left, flip the source rectangle width
    if (direction < 0) {
        sourceRec.width = -sourceRec.width;
    }

    // Destination rectangle (where and how big to draw)
    Rectangle destRec = {
        position.x,
        position.y,
        framewidth * scaleFactor,
        frameheight * scaleFactor
    };

    // Draw the sprite
    DrawTexturePro(
        sprite, 
        sourceRec, 
        destRec, 
        {0, 0}, 
        0.0f, 
        WHITE
    );
    // DrawRectangleLinesEx(attackRange, 1, RED);
}
        // Get the bounds for collision detection
        Rectangle GetBounds() const {
            return { position.x, position.y, framewidth * scaleFactor, frameheight * scaleFactor };
        }
    
        // Unload the texture when done
        void Unload() {
            UnloadTexture(sprite);
        }
};
class Character: public Entity{
    public:

    bool isJumping = false;
    float jumpSpeed = -11.0f;      // Upward velocity
    float velocityY = 0.0f;       // Current vertical speed
    float gravity = 0.4f;         // Downward acceleration
    float groundY;                // Original Y position (for landing)
    int jumpRow = 1;              // Sprite sheet row for jump

    bool isAttacking = false;
    float attackDuration = 0.2f;      // Attack lasts 0.5 seconds
    float attackTimer = 0.0f;
    int attackDamage = 20;            // Damage to enemy
    int attackRow = 3;     
    float attackCooldown = 1.0f;     
    bool hasDealtDamage = false;
    Sound jumpland = LoadSound("jumpland.wav");
    Sound atk = LoadSound("1.wav");
     

    Character(Vector2 startPos, float moveSpeed, const char* path, float groundY)
    : Entity(startPos, moveSpeed, path), groundY(groundY) {
        isJumping = false;
        velocityY = 0.0f;
        gravity = 0.4f;
        jumpSpeed = -11.0f;
        jumpRow = 1;
    }


    // Update function to handle input and movement
    void Update(float deltaTime, const Ground& ground, const std::vector<Platform>& platforms, std::vector<Enemy>& enemies) {
        // Update position based on input
        bool isMoving = false;
    
        if (IsKeyDown(KEY_A)) {
            position.x -= speed * deltaTime;
            isMoving = true;
        }
        if (IsKeyDown(KEY_D)) {
            position.x += speed * deltaTime;
            isMoving = true;
        }

        if (isMoving && !isJumping && !isAttacking) {
        timeSinceLastFrame += deltaTime;
        if (timeSinceLastFrame >= animationspeed) {
            timeSinceLastFrame = 0.0f;
            currentframe++;
            if (currentframe >= 9) currentframe = 0; // Loop frames
        }
        } else if (!isAttacking && !isJumping) {
            currentframe = 0; // Reset to idle when not moving
        }
        
        // Jump trigger
        if (IsKeyPressed(KEY_SPACE) && !isJumping) {
             PlaySound(jumpland);
            isJumping = true;
            velocityY = jumpSpeed;
        }
    
        // Apply gravity if jumping
        if (isJumping) {
            velocityY += gravity;
            position.y += velocityY;
    
            // Hit the ground
            if (position.y >= groundY) {
                position.y = groundY;
                isJumping = false;
                velocityY = 0.0f;
            }
        }
        
        if (IsKeyPressed(KEY_F) && !isAttacking) {
            PlaySound(atk);
            isAttacking = true;
            attackTimer = attackCooldown;
            currentframe = 0; // reset animation when attack starts
            hasDealtDamage = false;
    
            // Check attack hit on any enemy
            for (auto& enemy : enemies) {
                if (!enemy.isDead && CheckCollisionRecs(GetBounds(), enemy.GetBounds())) {
                    enemy.health -= attackDamage;
                    if (enemy.health < 0) enemy.health = 0;
                    hasDealtDamage = true;
                }
            }
        }
    
        if (isAttacking) {
            attackTimer -= deltaTime;
        
            // Update animation frames during attack
            timeSinceLastFrame += deltaTime;
            if (timeSinceLastFrame >= animationspeed) {
                timeSinceLastFrame = 0.0f;
                currentframe++;
                if (currentframe >= 10) {
                    // Only deal damage when the animation completes
                    if (!hasDealtDamage) {
                        for (auto& enemy : enemies) {
                            if (!enemy.isDead && CheckCollisionRecs(GetBounds(), enemy.GetBounds())) {
                                enemy.health -= attackDamage;
                                if (enemy.health < 0) enemy.health = 0;
                                hasDealtDamage = true;
                            }
                        }
                    }
                    currentframe = 0;
                    isAttacking = false;
                }
            }
            
            // Ensure attack animation plays fully before returning to normal state
            if (attackTimer <= 0.0f && currentframe == 0) {
                isAttacking = false;
            }
        }
    
        // Ground collision
        if (CheckCollisionRecs(GetBounds(), ground.GetBounds())) {
            position.y = ground.position.y - frameheight * scaleFactor;
            velocityY = 0;
            isJumping = false;
        }
    
        // Platform collisions
        for (const auto& platform : platforms) {
            if (CheckCollisionRecs(GetBounds(), platform.GetBounds())) {
                // Only land if falling downward
                if (velocityY > 0 && position.y + frameheight * scaleFactor <= platform.position.y + 10) {
                    position.y = platform.position.y - frameheight * scaleFactor;
                    velocityY = 0;
                    isJumping = false;
                }
            }
        }
    
        // Enemy collisions for damage
        for (auto& enemy : enemies) {
            if (!enemy.isDead && CheckCollisionRecs(GetBounds(), enemy.GetBounds())) {
                // Check if enemy is attacking and can deal damage
                if (enemy.DealDamageToPlayer()) {
                    // Apply damage based on enemy's attack damage value
                    health -= enemy.attackDamage;
                    if (health < 0) health = 0;
                }
                
                // Have enemy try to attack player when in range
                enemy.TryAttack(GetBounds(), deltaTime);
            }
        }
    }

    void Draw() override
    {
        int row;
        if (isAttacking) {
            row = attackRow;
        } else if (isJumping) {
            row = jumpRow;
        } else {
            row = 2; // walking or idle row
        }

        Rectangle sourceRec = {(float)(framewidth * currentframe), (float)(frameheight * row), (float)(framewidth), (float)(frameheight)}; // First row, frameWidth * currentFrame

        // Destination rectangle (where and how big to draw)
        Rectangle destRec = {
            position.x,
            position.y,
            framewidth * scaleFactor,
            frameheight * scaleFactor
        };

        // Origin point (top-left is fine here)
        Vector2 origin = { 0, 0 };
        // Draw the sprite scaled
        DrawTexturePro(sprite, sourceRec, destRec, origin, 0.0f, WHITE);
    }


    Rectangle GetBounds() const {
        return { position.x, position.y, framewidth * scaleFactor, frameheight * scaleFactor };
    }

    
    void Unload(){
        UnloadTexture(sprite);
    }
};