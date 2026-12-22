#include "view.h"
#include "model.h"
#include "controller.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

void playTetris() {
    GameModel model;
    model.initBoardData();

    Controller controller;

    SetTargetFPS(60);
    {
        InitWindow(View::windowW(), View::windowH(), "TETRIS");
        View view;
        view.initView();

        while (!WindowShouldClose())
        {
            controller.handleInput(model);
            model.progressiveDown();
            BeginDrawing();
            view.draw(model);
            EndDrawing();
        }
    }

    CloseWindow();
}

int main()
{
    #if defined(PLATFORM_WEB)
        emscripten_set_main_loop(playTetris, 0, 1);
    #else
        playTetris();
    #endif
}