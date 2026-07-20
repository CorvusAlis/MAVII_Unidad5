#pragma once

#include <vector>

#include <raylib.h>
#include <box2d.h>

#include "Player.h"
#include "Enemy.h"
#include "Goal.h"
#include "ContactListener.h"

using namespace std;

enum class GameState
{
    Playing,
    Victory,
    GameOver
};

class GameManager
{
private:

    b2World world;

    ContactListener contactListener;

    Player* player = nullptr;

    vector<Enemy*> enemies;

    Goal* goal = nullptr;

    GameState state = GameState::Playing;

    void CheckGameState();

public:

    GameManager();
    ~GameManager();

    void Update();
    void Draw();
};