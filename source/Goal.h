#pragma once

#include <raylib.h>
#include <box2d.h>

#include "Constantes.h"
#include "GameObject.h"

class Goal : public GameObject
{
private:

    b2Body* body = nullptr;

    float width;
    float height;

    Color color;

public:

    Goal(
        b2World& world,
        float x,
        float y,
        float width,
        float height,
        Color color = GREEN);

    ~Goal();

    void Draw();

    b2Body* GetBody() const override;
    GameObjectType GetType() const override;

    void OnBeginContact(GameObject* other) override;
    void OnEndContact(GameObject* other) override;

};