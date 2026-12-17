#pragma once

#include "raylib.h"
#include "model.h"

class View {
public:
	Color blockColours[8] = { GRAY, GREEN, RED, ORANGE, YELLOW, PURPLE, SKYBLUE, DARKBLUE };

	// Main Draw
	void draw(GameModel& model);

	// Section Draws
	void drawGameBoard(GameModel& model);

	// Drawing Helpers
	Rectangle getCellRect(int x, int y, float cellSize);

	static int windowW();
	static int windowH();
};