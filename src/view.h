#pragma once

#include "raylib.h"
#include "model.h"

class View {
public:
	Color blockColours[8] = { GRAY, GREEN, RED, ORANGE, YELLOW, PURPLE, SKYBLUE, DARKBLUE };

	void draw(GameModel& model);

	static int windowW();
	static int windowH();
};