#include "view.h"

void View::draw(GameModel& model) {
	ClearBackground(DARKGRAY);
	

	// Draw Game Board
	drawGameBoard(model);
	
	drawBlock(model.block);

	drawGameLines(model);
}

void View::drawGameBoard(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleRec(getCellRect(i, j), blockColours[model.gameBoard[i][j]]);
		}
	}
}

void View::drawGameLines(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleLinesEx(getCellRect(i, j), 2, BLACK);
		}
	}
}

void View::drawBlock(Block block) {
	std::vector<Position> tiles = block.cells[block.rotationState];
	for (Position tile : tiles) {
		DrawRectangleRec(getCellRect(tile.x, tile.y), blockColours[block.id]);
	}
}

Rectangle View::getCellRect(int x, int y) {
	return { LEFT + x * cellSize, TOP + y * cellSize, cellSize, cellSize };
}

void View::initView() {
	cellSize = static_cast<float>(windowH()) / 20.0f;
}

int View::windowW() {
	return 600;
}

int View::windowH() {
	return 1200;
}