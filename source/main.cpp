#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"
#include <box2d.h>
#include <vector>

#include "GameManager.h"
#include "Constantes.h"

using namespace std;


int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Infiltracion");
    SetTargetFPS(60);

    GameManager game;

    while (!WindowShouldClose())
    {
        //UPDATE
        game.Update();

        //DRAW - render
        game.Draw();
    }
    CloseWindow();

    return 0;
}