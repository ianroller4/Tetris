#include "view.h"

void View::draw(GameModel& model) {
	ClearBackground(DARKGRAY);
	

	// Draw Game Board
	drawGameBoard(model);
}

void View::drawGameBoard(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleRec(getCellRect(i, j, model.cellSize), blockColours[model.gameBoard[i][j]]);
			DrawRectangleLinesEx(getCellRect(i, j, model.cellSize), 2, BLACK);
		}
	}
}

Rectangle View::getCellRect(int x, int y, float cellSize) {
	return { GameModel::LEFT + x * cellSize, GameModel::TOP + y * cellSize, cellSize, cellSize };
}

int View::windowW() {
	return 600;
}

int View::windowH() {
	return 1200;
}