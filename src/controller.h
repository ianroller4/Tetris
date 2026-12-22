#pragma once

#include "model.h"
#include "raylib.h"

class Controller {
	public:
		void handleInput(GameModel& model);
};