//zona de sensor de generica (usada por ahora para enemigos)

#include "EnemySensor.h"

#include "Enemy.h"
#include "Player.h"

EnemySensor::EnemySensor(
    b2World& world,
    float x,
    float y,
    float width,
    float height,
    float sensorOffsetX,
    float sensorOffsetY,
    Enemy* owner,
    Player* detectedPlayer,
    Color color,
    bool visible)
{
    this->width = width;
    this->height = height;
    this->sensorOffsetX = sensorOffsetX;
    this->sensorOffsetY = sensorOffsetY;
    this->color = color;
    this->visible = visible;
    this->owner = owner;

    //creo un cuerpo
    b2BodyDef bodyDef;
    bodyDef.type = b2_kinematicBody;    //el sensor se mueve con el enemigo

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

    b2FixtureDef fixture;

    fixture.shape = &shape;

    //va a actuar como sensor
    fixture.isSensor = true;

    body->CreateFixture(&fixture);
    body->GetUserData().pointer = reinterpret_cast<uintptr_t>(this);
}

EnemySensor::~EnemySensor() {

}

void EnemySensor::Draw()
{
    //para debugg o si quiero no mostrar la zona de vision enemiga
    if (!visible)
        return;

    b2Vec2 pos = body->GetPosition();

    Rectangle area;

    area.width = width;
    area.height = height;

    area.x = pos.x * SCALE - width / 2.0f;
    area.y = pos.y * SCALE - height / 2.0f;

    DrawRectangleRec(area, Fade(color, 0.5f));

    DrawRectangleLinesEx(area,2,color);
}

void EnemySensor::Update(float deltaTime)
{
    if (!playerDetected)
        return;

    detectionTimer += deltaTime;

    if (detectionTimer >= detectionDelay)
    {
        owner->OnPlayerDetected(detectedPlayer);
    }
}

void EnemySensor::OnBeginContact(GameObject* other)
{
    if (other->GetType() != GameObjectType::Player)
        return;

    detectedPlayer = static_cast<Player*>(other);
    playerDetected = true;  //detecta el jugador pero todavia no tira gameover
}

void EnemySensor::OnEndContact(GameObject* other)
{
    if (other->GetType() != GameObjectType::Player)
        return;

    //el jugador salio del sensor
    detectedPlayer = nullptr;
    playerDetected = false;
    detectionTimer = 0.0f;
}

void EnemySensor::SetPosition(float x, float y)
{
    body->SetTransform(
        b2Vec2(
            (x + width / 2.0f) / SCALE,
            (y + height / 2.0f) / SCALE
        ),
        0.0f);
}

b2Body* EnemySensor::GetBody() const
{
    return body;
}

GameObjectType EnemySensor::GetType() const
{
    return GameObjectType::EnemySensor;
}

float EnemySensor::GetOffsetX() const
{
    return sensorOffsetX;
}

float EnemySensor::GetOffsetY() const
{
    return sensorOffsetY;
}

float EnemySensor::GetWidth() const
{
    return width;
}

float EnemySensor::GetHeight() const
{
    return height;
}