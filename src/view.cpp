#include "view.h"

void View::initView() {
	cellSize = static_cast<float>(windowH() * 0.95f) / 20.0f;
	top = (windowH() - cellSize * GameModel::B_HEIGHT) / 2.0f;
	left = (windowW() - cellSize * GameModel::B_WIDTH) / 2.0f;

	miniCellSize = cellSize * 0.5f;
}

void View::draw(GameModel& model) {
	ClearBackground(DARKGRAY);

	// Draw Game Board
	drawGameBoard(model);
	drawGameBoardBorder();
	
	drawBlock(model.block);
	drawNextBlocks(model);

	drawGameLines(model);

	drawNextBlocks(model);

	drawLevel(model);

	drawScore(model);
}

void View::drawGameBoard(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleRec(getCellRect(i, j), blockColours[model.gameBoard[i][j]]);
		}
	}
}

void View::drawGameBoardBorder() {
	DrawRectangleLinesEx(getGameBorderRect(), borderThickness, BLACK);
}

void View::drawGameLines(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleLinesEx(getCellRect(i, j), 2, BLACK);
		}
	}
}

void View::drawBlock(Block block) {
	std::vector<Position> tiles = block.getCellPositions();
	for (Position tile : tiles) {
		DrawRectangleRec(getCellRect(tile.x, tile.y), blockColours[block.id]);
	}
}

void View::drawNextBlocks(GameModel& model) {
	Rectangle border = getGameBorderRect();
	float nextLeft = border.x + border.width;
	float nextTop = border.y + border.height * 0.1f;
	float nextWidth = border.x * 0.8f;
	float nextHeight = border.height * 0.575f;

	Rectangle nextRec = { nextLeft, nextTop, nextWidth, nextHeight };
	const char* text = "NEXT";
	int fontSize = 40;
	float textWidth = MeasureText(text, fontSize);
	float textX = (nextRec.width - textWidth) / 2.0f + nextRec.x;
	float textY = nextRec.y + fontSize * 0.1f;

	float miniRecWH = nextRec.width * 0.75f;
	float miniRecX = (nextRec.width - miniRecWH) / 2.0f + nextRec.x;
	float miniRecY = nextRec.y + fontSize * 1.2f;

	Rectangle miniRecOne = {miniRecX, miniRecY, miniRecWH, miniRecWH};
	Rectangle miniRecTwo = { miniRecX, miniRecY + miniRecWH * 1.1f, miniRecWH, miniRecWH };
	Rectangle miniRecThree = { miniRecX, miniRecTwo.y + miniRecWH * 1.1f, miniRecWH, miniRecWH };


	DrawRectangleRec(nextRec, GRAY);
	DrawText(text, textX, textY, fontSize, BLACK);
	DrawRectangleRec(miniRecOne, BLACK);
	DrawRectangleRec(miniRecTwo, BLACK);
	DrawRectangleRec(miniRecThree, BLACK);

	// Draw next block
	std::vector<Position> tiles = model.nextBlock.cells[3];
	float tx;
	float ty;
	if (model.nextBlock.id == 3) {
		ty = (miniRecOne.height - miniCellSize) / 2.0f + miniRecOne.y;
		tx = (miniRecOne.width - 4 * miniCellSize) / 2.0f + miniRecOne.x;
	}
	else if (model.nextBlock.id == 4) {
		ty = (miniRecOne.height - 2 * miniCellSize) / 2.0f + miniRecOne.y;
		tx = (miniRecOne.width - 2 * miniCellSize) / 2.0f + miniRecOne.x;
	}
	else {
		ty = (miniRecOne.height - 2 * miniCellSize) / 2.0f + miniRecOne.y;
		tx = (miniRecOne.width - 3 * miniCellSize) / 2.0f + miniRecOne.x;
	}
	for (Position tile : tiles) {
		DrawRectangle(tx + tile.x * miniCellSize, ty + tile.y * miniCellSize, miniCellSize, miniCellSize, WHITE);
	}

	// Draw next next block
	tiles = model.nnBlock.cells[3];
	if (model.nnBlock.id == 3) {
		ty = (miniRecTwo.height - miniCellSize) / 2.0f + miniRecTwo.y;
		tx = (miniRecTwo.width - 4 * miniCellSize) / 2.0f + miniRecTwo.x;
	}
	else if (model.nnBlock.id == 4) {
		ty = (miniRecTwo.height - 2 * miniCellSize) / 2.0f + miniRecTwo.y;
		tx = (miniRecTwo.width - 2 * miniCellSize) / 2.0f + miniRecTwo.x;
	}
	else {
		ty = (miniRecTwo.height - 2 * miniCellSize) / 2.0f + miniRecTwo.y;
		tx = (miniRecTwo.width - 3 * miniCellSize) / 2.0f + miniRecTwo.x;
	}
	for (Position tile : tiles) {
		DrawRectangle(tx + tile.x * miniCellSize, ty + tile.y * miniCellSize, miniCellSize, miniCellSize, WHITE);
	}

	// Draw next next next block
	tiles = model.nnnBlock.cells[3];
	if (model.nnnBlock.id == 3) {
		ty = (miniRecThree.height - miniCellSize) / 2.0f + miniRecThree.y;
		tx = (miniRecThree.width - 4 * miniCellSize) / 2.0f + miniRecThree.x;
	}
	else if (model.nnnBlock.id == 4) {
		ty = (miniRecThree.height - 2 * miniCellSize) / 2.0f + miniRecThree.y;
		tx = (miniRecThree.width - 2 * miniCellSize) / 2.0f + miniRecThree.x;
	}
	else {
		ty = (miniRecThree.height - 2 * miniCellSize) / 2.0f + miniRecThree.y;
		tx = (miniRecThree.width - 3 * miniCellSize) / 2.0f + miniRecThree.x;
	}
	for (Position tile : tiles) {
		DrawRectangle(tx + tile.x * miniCellSize, ty + tile.y * miniCellSize, miniCellSize, miniCellSize, WHITE);
	}
}

void View::drawLevel(GameModel& model) {
	Rectangle border = getGameBorderRect();
	float levelLeft = border.x + border.width;
	float levelTop = border.y + border.height * 0.05f;
	float levelWidth = border.x * 0.8f;
	float levelHeight = border.height * 0.04f;

	Rectangle levelRec = { levelLeft, levelTop, levelWidth, levelHeight };
	DrawRectangleRec(levelRec, GRAY);

	std::string text = "LEVEL: " + std::to_string(model.level);
	int fontSize = 40;
	float textWidth = MeasureText(text.c_str(), fontSize);
	float textX = (levelRec.width - textWidth) / 2.0f + levelRec.x;
	float textY = (levelRec.height - fontSize) / 2.0f + levelRec.y;
	DrawText(text.c_str(), textX, textY, fontSize, BLACK);
}

void View::drawScore(GameModel& model) {
	int fontSize = 40;
	Rectangle border = getGameBorderRect();
	float scoreLeft = border.x + border.width;
	float scoreTop = border.y + border.height * 0.7f;
	float scoreWidth = border.x * 0.8f;
	float scoreHeight = fontSize * 2.5f;

	Rectangle scoreRec = { scoreLeft, scoreTop, scoreWidth, scoreHeight };
	DrawRectangleRec(scoreRec, GRAY);

	std::string text = "SCORE:";
	float textWidth = MeasureText(text.c_str(), fontSize);
	float textX = (scoreRec.width - textWidth) / 2.0f + scoreRec.x;
	float textY = fontSize / 4.0f + scoreRec.y;
	DrawText(text.c_str(), textX, textY, fontSize, BLACK);

	text = std::to_string(model.score);
	textWidth = MeasureText(text.c_str(), fontSize);
	textX = (scoreRec.width - textWidth) / 2.0f + scoreRec.x;
	textY = fontSize / 4.0f + fontSize * 1.25f + scoreRec.y;
	DrawText(text.c_str(), textX, textY, fontSize, BLACK);
}

Rectangle View::getCellRect(int x, int y) {
	return { left + x * cellSize, top + y * cellSize, cellSize, cellSize };
}

Rectangle View::getGameBorderRect() {
	return { left - borderThickness, top - borderThickness, cellSize * GameModel::B_WIDTH + borderThickness * 2, cellSize * GameModel::B_HEIGHT + borderThickness * 2 };
}

int View::windowW() {
	return 1200;
}

int View::windowH() {
	return 1200;
}