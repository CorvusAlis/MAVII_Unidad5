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

    //horizontal
    enemies.push_back(
        new Enemy(
            world,
            350,
            250,
            72,
            72,
            100.0f,
            { 350,250 },
            { 650,250 },
            "assets/enemy.png"));

    //vertical
    enemies.push_back(
        new Enemy(
            world,
            780,
            120,
            72,
            72,
            100.0f,
            { 780,120 },
            { 780,420 },
            "assets/enemy.png"));

    //fijo
    enemies.push_back(
        new Enemy(
            world,
            100,
            350,
            72,
            72,
            0.0f,
            { 520,520 },
            { 520,520 },
            "assets/enemy.png"));

    goal = new Goal(
        world,
        850,
        450,
        120,
        120,
        "assets/clouds.png");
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

    goal->Update(GetFrameTime());

    world.Step(
        GetFrameTime(),
        8,
        3);

    CheckGameState();
}

void GameManager::Draw()
{
    BeginDrawing();

    ClearBackground({203,219,252,255});

    goal->Draw();

    for (Enemy* enemy : enemies)
    {
        enemy->Draw();
    }

    player->Draw();

    if (state == GameState::Victory)
    {
        DrawRectangle(
            0,
            0,
            SCREEN_WIDTH,
            SCREEN_HEIGHT,
            Fade(BLACK, 0.7f)
        );

        DrawText(
            "VICTORIA!",
            420,
            250,
            45,
            GREEN);

        DrawText(
            "Llegaste a la meta!",
            SCREEN_WIDTH / 2 - 80,
            SCREEN_HEIGHT / 2,
            25,
            WHITE);
    }

    if (state == GameState::GameOver)
    {
        DrawRectangle(
            0,
            0,
            SCREEN_WIDTH,
            SCREEN_HEIGHT,
            Fade(BLACK, 0.7f)
        );

        DrawText(
            "GAME OVER",
            390,
            250,
            45,
            RED);

        DrawText(
            "Fuiste descubierto!",
            SCREEN_WIDTH / 2 - 140,
            SCREEN_HEIGHT / 2,
            25,
            WHITE);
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