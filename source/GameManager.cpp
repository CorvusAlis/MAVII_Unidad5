#include "GameManager.h"
#include "Constantes.h"

GameManager::GameManager()
    : world(b2Vec2(0.0f, 0.0f))
{
    world.SetContactListener(&contactListener);

    player = new Player(
        world,
        100,
        100,
        64,
        64,
        PLAYER_SPEED,
        "assets/player.png");

    enemies.push_back(
        new Enemy(
            world,
            450,
            250,
            72,
            72,
            ENEMY_SPEED,
            { 350,250 },
            { 650,250 },
            "assets/enemy.png"));

    goal = new Goal(
        world,
        900,
        500,
        80,
        80);
}

GameManager::~GameManager()
{
    delete player;

    for (Enemy* enemy : enemies)
    {
        delete enemy;
    }

    enemies.clear();

    delete goal;
}

void GameManager::Update()
{
    if (state != GameState::Playing)
        return;

    player->Update();

    for (Enemy* enemy : enemies)
    {
        enemy->Update();
    }

    world.Step(
        GetFrameTime(),
        8,
        3);

    CheckGameState();
}

void GameManager::Draw()
{
    BeginDrawing();

    ClearBackground(RAYWHITE);

    goal->Draw();

    for (Enemy* enemy : enemies)
    {
        enemy->Draw();
    }

    player->Draw();

    if (state == GameState::Victory)
    {
        DrawText(
            "VICTORIA!",
            420,
            20,
            30,
            GREEN);
    }

    if (state == GameState::GameOver)
    {
        DrawText(
            "GAME OVER",
            390,
            20,
            30,
            RED);
    }

    EndDrawing();
}

void GameManager::CheckGameState()
{
    if (player->GetState() == PlayerState::GoalReached)
    {
        state = GameState::Victory;
    }

    if (player->GetState() == PlayerState::Detected)
    {
        state = GameState::GameOver;
    }
}