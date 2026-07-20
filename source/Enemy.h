#pragma once

#include <raylib.h>
#include <raymath.h>
#include <box2d.h>

#include "Constantes.h"
#include "GameObject.h"

class Player;
class EnemySensor;

enum class EnemyState
{
    Idle,
    Patrolling,
    Alerted
};

class Enemy : public GameObject
{

private:

    b2Body* body = nullptr;

    Texture2D texture{};

    EnemySensor* sensor = nullptr;

    float width;
    float height;
    float speed;

    Vector2 pointA;
    Vector2 pointB;

    //para cambiar la direccion en la que mira el sprite
    bool movingToPointB = true;
    bool facingRight = true;

    EnemyState state = EnemyState::Patrolling;
    EnemyState newState;

    void UpdatePatrol();
    void UpdateSensor();
    void UpdateState();

    const char* GetStateName() const;

public:

    Enemy(
        b2World& world,
        float x,
        float y,
        float width,
        float height,
        float speed,
        Vector2 pointA,
        Vector2 pointB,
        const char* texturePath);

    ~Enemy();

    void Update();
    void Draw();

    // GameObject
    b2Body* GetBody() const override;
    GameObjectType GetType() const override;

    void OnBeginContact(GameObject* other) override;
    void OnEndContact(GameObject* other) override;

    void OnPlayerDetected(Player* player);
    void SetState(EnemyState newState);
};