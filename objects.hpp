#pragma once
#include "raylib.h"

class GameObject {
    public:
        Vector2 position;
        float width, height;
    
        GameObject(Vector2 pos, float w, float h) : position(pos), width(w), height(h) {}
    
        virtual void Draw() {
            DrawRectangle((int)position.x, (int)position.y, (int)width, (int)height, DARKBROWN);
        }
    
        Rectangle GetBounds() const {
            return { position.x, position.y, width, height };
        }
    };
    class Ground : public GameObject {
        public:
            Ground(Vector2 pos, float w, float h) : GameObject(pos, w, h) {}
            // Optionally override Draw() for different look
        };

    class Platform : public GameObject {
        public:
            Platform(Vector2 pos, float w, float h) : GameObject(pos, w, h) {}
            
        void Draw() override {
            DrawRectangle((int)position.x, (int)position.y, (int)width, (int)height, DARKBROWN);
                }
            };
            
     