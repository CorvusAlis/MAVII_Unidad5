#pragma once

#include <raylib.h>
#include <box2d.h>

#include "Constantes.h"
#include "GameObject.h"

enum class PlayerState
{
    Idle,
    Moving,
    Detected,
    GoalReached
};

class Player : public GameObject
{

private:

    b2Body* body = nullptr;

    Texture2D texture{};

    float width;
    float height;

    float speed;

    Vector2 movement = { 0.0f, 0.0f };  //movimiento en diagonal segun vector normalizado

    PlayerState state = PlayerState::Idle;

    //separo el upodate en control de movimiento y cambios de estado
    void HandleInput();
    void UpdateState();

    //para mostrar el estado
    const char* GetStateName() const;

public:

    Player(
        b2World& world,
        float x,
        float y,
        float width,
        float height,
        float speed,
        const char* texturePath);

    ~Player();

    void Update();
    void Draw();

    void Detect();
    void ReachGoal();

    b2Body* GetBody() const override;
    GameObjectType GetType() const override;

    void OnBeginContact(GameObject* other) override;
    void OnEndContact(GameObject* other) override;

    PlayerState GetState() const;
};