#include "Player.h"
#include "raymath.h"

#include <cmath>

Player::Player(
    b2World& world,
    float x,
    float y,
    float width,
    float height,
    float speed,
    const char* texturePath)
{
    this->width = width;
    this->height = height;
    this->speed = speed;

    texture = LoadTexture(texturePath);

    //body
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.fixedRotation = true;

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
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.3f;

    body->CreateFixture(&fixtureDef);

    body->GetUserData().pointer =
        reinterpret_cast<uintptr_t>(this);
}

Player::~Player()
{
    UnloadTexture(texture);
}

void Player::Update()
{
    HandleInput();
    UpdateState();
}

void Player::HandleInput()
{
    movement = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_W))
        movement.y -= 1.0f;

    if (IsKeyDown(KEY_S))
        movement.y += 1.0f;

    if (IsKeyDown(KEY_A))
        movement.x -= 1.0f;

    if (IsKeyDown(KEY_D))
        movement.x += 1.0f;

    //normalizo direccion
    if (Vector2Length(movement) > 0.0f)
    {
        movement = Vector2Normalize(movement);
    }

    //set velocidad
    body->SetLinearVelocity(
        b2Vec2(
            movement.x * speed / SCALE,
            movement.y * speed / SCALE
        )
    );
}

void Player::UpdateState()
{
    if (state == PlayerState::Detected ||
        state == PlayerState::GoalReached)
    {
        return;
    }

    if (movement.x == 0.0f &&
        movement.y == 0.0f)
    {
        state = PlayerState::Idle;
    }
    else
    {
        state = PlayerState::Moving;
    }
}

void Player::Draw()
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

void Player::OnBeginContact(GameObject* other)
{   
    //esto queda vacio por ahora, para otras interacciones que no usen timer (quizas refactorizar en algun momento?)
    switch (other->GetType())
    {
    default:
        break;
    }
}

void Player::Detect()
{
    state = PlayerState::Detected;
}

void Player::ReachGoal()
{
    state = PlayerState::GoalReached;
}

void Player::OnEndContact(GameObject* other)
{
    //dev
}

b2Body* Player::GetBody() const
{
    return body;
}

GameObjectType Player::GetType() const
{
    return GameObjectType::Player;
}

PlayerState Player::GetState() const
{
    return state;
}

const char* Player::GetStateName() const
{
    switch (state)
    {
    case PlayerState::Idle:
        return "Idle";

    case PlayerState::Moving:
        return "Moving";

    case PlayerState::Detected:
        return "Detected!";

    case PlayerState::GoalReached:
        return "Goal Reached!";

    default:
        return "";
    }
}