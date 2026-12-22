#include "controller.h"

void Controller::handleInput(GameModel& model) {
	// Movement controls
	if (IsKeyPressed(KEY_DOWN)) {
		model.block.move(0, 1);
	}
	if (IsKeyPressed(KEY_LEFT)) {
		model.block.move(-1, 0);
	}
	if (IsKeyPressed(KEY_RIGHT)) {
		model.block.move(1, 0);
	}

	// Rotate controls
	if (IsKeyPressed(KEY_Z)) {
		model.block.rotateLeft();
	}
	if (IsKeyPressed(KEY_X)) {
		model.block.rotateRight();
	}
}