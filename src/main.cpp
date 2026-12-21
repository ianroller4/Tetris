#include "view.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

void playTetris() {
    GameModel model;
    model.initBoardData();

    SetTargetFPS(60);
    {
        InitWindow(View::windowW(), View::windowH(), "TETRIS");
        View view;
        view.initView();

        while (!WindowShouldClose())
        {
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