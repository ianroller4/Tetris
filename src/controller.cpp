#include "controller.h"

void Controller::handleInput(GameModel& model) {
	if (model.gameState == GameModel::GameState::PLAYING) {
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

		// Pause control
		if (IsKeyPressed(KEY_P)) {
			model.pauseGame();
		}

		// Game reset control
		if (IsKeyPressed(KEY_R)) {
			model.resetGame();
		}
	}
	else if (model.gameState == GameModel::GameState::GAME_START) {
		if (IsKeyPressed(KEY_SPACE)) {
			model.gameState = GameModel::GameState::PLAYING;
		}

		// Game reset control
		if (IsKeyPressed(KEY_R)) {
			model.resetGame();
		}
	}
	else if (model.gameState == GameModel::GameState::LOST) {
		// Game reset control
		if (IsKeyPressed(KEY_R)) {
			model.resetGame();
		}
	}
	else if (model.gameState == GameModel::GameState::PAUSED) {
		// Pause control
		if (IsKeyPressed(KEY_P)) {
			model.pauseGame();
		}

		// Game reset control
		if (IsKeyPressed(KEY_R)) {
			model.resetGame();
		}
	}
	
}