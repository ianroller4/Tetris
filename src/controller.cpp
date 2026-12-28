#include "controller.h"

void Controller::handleInput(GameModel& model) {
	// Movement controls
	if (IsKeyPressed(KEY_DOWN)) {
		model.moveBlockDown();
	}
	if (IsKeyPressed(KEY_LEFT)) {
		model.moveBlockLeft();
	}
	if (IsKeyPressed(KEY_RIGHT)) {
		model.moveBlockRight();
	}
	if (IsKeyPressed(KEY_SPACE)) {
		model.dropBlock();
	}

	// Holding controls
	if (IsKeyPressed(KEY_UP)) {
		model.hold();
	}

	// Rotate controls
	if (IsKeyPressed(KEY_Z)) {
		model.rotateBlockLeft();
	}
	if (IsKeyPressed(KEY_X)) {
		model.rotateBlockRight();
	}

	// Game reset control
	if (IsKeyPressed(KEY_R)) {
		model.resetGame();
	}
}