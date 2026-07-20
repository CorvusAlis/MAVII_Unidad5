#pragma once

#include <raylib.h>
#include <box2d.h>

#include "Constantes.h"
#include "GameObject.h"

class Player;

class Goal : public GameObject
{
private:

    b2Body* body = nullptr;

    float width;
    float height;

    Texture2D texture{};

    Player* playerInside = nullptr;

    bool playerDetected = false;

    float goalTimer = 0.0f;
    float goalDelay = 0.2f;

public:

    Goal(
        b2World& world,
        float x,
        float y,
        float width,
        float height,
        const char* texturePath);

    ~Goal();

    void Draw();
    void Update(float deltaTime);

    b2Body* GetBody() const override;
    GameObjectType GetType() const override;

    void OnBeginContact(GameObject* other) override;
    void OnEndContact(GameObject* other) override;

};