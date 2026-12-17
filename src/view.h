#pragma once

#include "raylib.h"
#include "model.h"

class View {
public:
	Color blockColours[8] = { GRAY, GREEN, RED, ORANGE, YELLOW, PURPLE, SKYBLUE, DARKBLUE };

	void draw(GameModel& model);

	void drawGameBoard(GameModel& model);

	Rectangle getCellRect(int x, int y, float cellSize);

	static int windowW();
	static int windowH();
};