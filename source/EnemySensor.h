#pragma once

#include <raylib.h>
#include <box2d.h>

#include "Constantes.h"
#include "GameObject.h"

class Enemy;
class Player;

class EnemySensor : public GameObject
{
private:

    b2Body* body = nullptr;

    float width;
    float height;
    float sensorOffsetX;
    float sensorOffsetY;

    Color color;
    bool visible;

    Enemy* owner = nullptr; //indico de que enemigo es el sensor
    Player* detectedPlayer = nullptr;

    //agrego un delay para que no sea gameover inmediato al chocar jugador y sensor
    float detectionTimer = 0.0f;
    float detectionDelay = 0.2f;

    bool playerDetected = false;

public:

    EnemySensor(
        b2World& world,
        float x,
        float y,
        float width,
        float height,
        float sensorOffsetX,
        float sensorOffsetY,
        Enemy* owner,
        Player* detectedPlayer,
        Color color = RED,
        bool visible = true);

    ~EnemySensor();

    void Draw();
    void Update(float deltaTime);
    void SetPosition(float x, float y);

    b2Body* GetBody() const override;
    GameObjectType GetType() const override;
    float GetOffsetX() const;
    float GetOffsetY() const;
    float GetWidth() const ;
    float GetHeight() const;

    void OnBeginContact(GameObject* other) override;
    void OnEndContact(GameObject* other) override;
};