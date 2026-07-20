#include "Constantes.h"
#include "Enemy.h"
#include "EnemySensor.h"
#include "Player.h"

Enemy::Enemy(
    b2World& world,
    float x,
    float y,
    float width,
    float height,
    float speed,
    Vector2 pointA,
    Vector2 pointB,
    const char* texturePath)
{
    this->width = width;
    this->height = height;
    this->speed = speed;
    this->pointA = pointA;
    this->pointB = pointB;

    texture = LoadTexture(texturePath);

    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.fixedRotation = true;

    bodyDef.position.Set(
        (x + width / 2.0f) / SCALE,
        (y + height / 2.0f) / SCALE);

    body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;

    shape.SetAsBox(
        (width / 2.0f) / SCALE,
        (height / 2.0f) / SCALE);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.3f;

    body->CreateFixture(&fixtureDef);

    body->GetUserData().pointer =
        reinterpret_cast<uintptr_t>(this);

    //creacion del sensor del enemigo
    sensor = new EnemySensor(
        world,
        x,
        y,
        90,
        50,
        0, //offsetX - distancia de render del sensor a partir del borde del sprite
        15,  //offsety
        this, //asigno este enemigo al sensor
        RED,
        true);  //el sensor por ahora siempre va a estar activo
}

Enemy::~Enemy()
{
    delete sensor;
    UnloadTexture(texture);
}

void Enemy::Update()
{
    UpdateState();

    UpdatePatrol();

    UpdateSensor();

    sensor->Update(GetFrameTime());
}

void Enemy::UpdatePatrol()
{
    Vector2 current =
    {
        body->GetPosition().x * SCALE,
        body->GetPosition().y * SCALE
    };

    Vector2 target =
        movingToPointB ? pointB : pointA;

    Vector2 direction =
    {
        target.x - current.x,
        target.y - current.y
    };

    float distance = Vector2Length(direction);

    if (distance < 5.0f)
    {
        movingToPointB = !movingToPointB;

        body->SetLinearVelocity({ 0,0 });

        return;
    }

    direction = Vector2Normalize(direction);

    facingRight = (direction.x >= 0);

    body->SetLinearVelocity(
        b2Vec2(
            direction.x * speed / SCALE,
            direction.y * speed / SCALE));
}

void Enemy::UpdateSensor(){
    b2Vec2 position = body->GetPosition();

    float enemyX = position.x * SCALE - width / 2.0f;
    float enemyY = position.y * SCALE - height / 2.0f;

    float sensorX;

    if (facingRight)
    {
        sensorX = enemyX + width + sensor->GetOffsetX();
    }
    else
    {
        sensorX = enemyX - sensor->GetWidth() - sensor->GetOffsetX();
    }

    sensor->SetPosition(
        sensorX,
        enemyY + sensor->GetOffsetY());
}

void Enemy::UpdateState()   //basado en si el enemigo se mueve o no
{
    if (speed == 0) {
        state = EnemyState::Idle;
    }
    else state = EnemyState::Patrolling;
}

void Enemy::Draw()
{
    sensor->Draw(); //dibujo primero el sensor y dps el sprite, asi queda por debajo del enemigo

    b2Vec2 position = body->GetPosition();

    Rectangle source =
    {
        0,
        0,
        facingRight ? (float)texture.width : -(float)texture.width, //flip horizontal de sprite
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
        WHITE);

    const char* stateText = GetStateName();

    int fontSize = 18;
    int textWidth = MeasureText(stateText, fontSize);

    DrawText(
        stateText,
        (int)(position.x * SCALE - textWidth / 2),
        (int)(position.y * SCALE - height / 2.0f - 22),
        fontSize,
        BLACK);
}

void Enemy::OnPlayerDetected(Player* player)
{
    player->Detect();
    state = EnemyState::Idle;
}

void Enemy::OnBeginContact(GameObject* other)
{}

void Enemy::OnEndContact(GameObject* other)
{}

b2Body* Enemy::GetBody() const
{
    return body;
}

GameObjectType Enemy::GetType() const
{
    return GameObjectType::Enemy;
}

const char* Enemy::GetStateName() const
{
    switch (state)
    {
    case EnemyState::Idle:
        return "Idle";

    case EnemyState::Patrolling:
        return "Patrolling";

    case EnemyState::Alerted:
        return "Alerted!";

    default:
        return "";
    }
}

void Enemy::SetState(EnemyState newState) {
    state = newState;
}