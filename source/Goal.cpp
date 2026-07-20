#include "Goal.h"
#include "Player.h"

Goal::Goal(
    b2World& world,
    float x,
    float y,
    float width,
    float height,
    const char* texturePath)
{
    this->width = width;
    this->height = height;

    texture = LoadTexture(texturePath);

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

    Rectangle source =
    {
        0,
        0,
        (float)texture.width,
        (float)texture.height
    };

    Rectangle dest =
    {
        position.x * SCALE,
        position.y * SCALE,
        width,
        height
    };

    DrawTexturePro(
        texture,
        source,
        dest,
        { width / 2.0f, height / 2.0f },
        0.0f,
        WHITE
    );
}

void Goal::OnBeginContact(GameObject* other)
{
    if (other->GetType() != GameObjectType::Player)
        return;

    playerInside = static_cast<Player*>(other);
    playerDetected = true;
}

void Goal::OnEndContact(GameObject* other)
{
    if (other != playerInside)
        return;

    playerInside = nullptr;
    playerDetected = false;
    goalTimer = 0.0f;
}

void Goal::Update(float deltaTime)
{
    if (!playerDetected)
        return;

    goalTimer += deltaTime;

    if (goalTimer >= goalDelay)
    {
        playerInside->ReachGoal();

        playerInside = nullptr;
        playerDetected = false;
        goalTimer = 0.0f;
    }
}

b2Body* Goal::GetBody() const
{
    return body;
}

GameObjectType Goal::GetType() const
{
    return GameObjectType::Goal;
}