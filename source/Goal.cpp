#include "Goal.h"

Goal::Goal(
    b2World& world,
    float x,
    float y,
    float width,
    float height,
    Color color)
{
    this->width = width;
    this->height = height;
    this->color = color;

    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;

    bodyDef.position.Set(
        (x + width / 2.0f) / SCALE,
        (y + height / 2.0f) / SCALE
    );

    body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;

    shape.SetAsBox(
        (width / 2.0f) / SCALE,
        (height / 2.0f) / SCALE
    );

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.isSensor = true;

    body->CreateFixture(&fixtureDef);

    body->GetUserData().pointer =
        reinterpret_cast<uintptr_t>(this);
}

Goal::~Goal()
{}

void Goal::Draw()
{
    b2Vec2 position = body->GetPosition();

    Rectangle area;

    area.width = width;
    area.height = height;

    area.x = position.x * SCALE - width / 2.0f;
    area.y = position.y * SCALE - height / 2.0f;

    DrawRectangleRec(
        area,
        Fade(color, 0.5f));

    DrawRectangleLinesEx(
        area,
        2,
        color);
}

void Goal::OnBeginContact(GameObject* other)
{
    //dev condicion de victoria
}

void Goal::OnEndContact(GameObject* other)
{}

b2Body* Goal::GetBody() const
{
    return body;
}

GameObjectType Goal::GetType() const
{
    return GameObjectType::Goal;
}