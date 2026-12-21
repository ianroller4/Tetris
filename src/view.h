#pragma once

#include "raylib.h"
#include "model.h"

class View {
public:
	float cellSize = 20.0f;

	static constexpr float TOP = 0.0f;
	static constexpr float LEFT = 0.0f;

	Color blockColours[8] = { GRAY, GREEN, RED, ORANGE, YELLOW, PURPLE, SKYBLUE, DARKBLUE };

	// Main Draw
	void draw(GameModel& model);

	// Section Draws
	void drawGameBoard(GameModel& model);

	// Drawing Helpers
	Rectangle getCellRect(int x, int y);

	void initView();
	static int windowW();
	static int windowH();
};