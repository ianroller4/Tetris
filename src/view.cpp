#include "view.h"

void View::initView() {
	cellSize = static_cast<float>(windowH() * 0.8f) / 20.0f;
	top = (windowH() - cellSize * GameModel::B_HEIGHT) / 2.0f;
	left = (windowW() - cellSize * GameModel::B_WIDTH) / 2.0f;

	miniCellSize = cellSize * 0.5f;
}

void View::draw(GameModel& model) {
	ClearBackground(bgColor);

	// Draw Game Board
	drawGameBoard(model);
	drawGameBoardBorder();
	
	drawCurrentBlock(model.block);
	drawGhostBlock(model.ghostBlock);

	drawGameLines(model);

	drawHeldBlock(model);
	drawNextBlocks(model);

	drawLevel(model);
	drawScore(model);
	drawLinesTillNextLevel(model);

	drawGameState(model);
}

void View::drawGameBoard(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleRec(getCellRect(i, j), blockColours[model.gameBoard[i][j]]);
		}
	}
}

void View::drawGameBoardBorder() {
	DrawRectangleRoundedLinesEx(getGameBorderRect(), 0.1f, 1000, borderThickness, BLACK);
	//DrawRectangleLinesEx(getGameBorderRect(), borderThickness, BLACK);
}

void View::drawGameLines(GameModel& model) {
	for (int i = 0; i < model.gameBoard.size(); i++) {
		for (int j = 0; j < model.gameBoard[i].size(); j++) {
			DrawRectangleLinesEx(getCellRect(i, j), 2, BLACK);
		}
	}
}

void View::drawCurrentBlock(Block block) {
	std::vector<Position> tiles = block.getCellPositions();
	for (Position tile : tiles) {
		DrawRectangleRec(getCellRect(tile.x, tile.y), blockColours[block.id]);
	}
}

void View::drawGhostBlock(Block block) {
	std::vector<Position> tiles = block.getCellPositions();
	for (Position tile : tiles) {
		DrawRectangleRec(getCellRect(tile.x, tile.y), ghostColours[block.id]);
	}
}

void View::drawLevel(GameModel& model) {
	Rectangle border = getGameBorderRect();

	float levelWidth = border.x * 0.75f;
	float levelHeight = border.height * 0.1f;
	Rectangle levelRec = { border.x + border.width, border.y + (border.height - border.height * 0.35f), levelWidth, levelHeight };
	
	DrawRectangleRounded(levelRec, 0.2f, 1000, blockColours[0]);
	DrawRectangleRoundedLinesEx(levelRec, 0.2f, 1000, borderThickness, BLACK);

	std::string levelTxt = "Level: " + std::to_string(model.level);
	float fontSize = 45;
	float textX = levelRec.x + levelRec.width * 0.1f;
	float textY = (levelRec.height - fontSize) / 2.0f + levelRec.y;
	DrawText(levelTxt.c_str(), textX, textY, fontSize, BLACK);
}

void View::drawScore(GameModel& model) {
	Rectangle border = getGameBorderRect();

	float scoreWidth = border.x * 0.75f;
	float scoreHeight = border.height * 0.2f;
	Rectangle scoreRec = {border.x + border.width, border.y + (border.height - scoreHeight), scoreWidth, scoreHeight};

	DrawRectangleRounded(scoreRec, 0.1f, 1000, blockColours[0]);
	DrawRectangleRoundedLinesEx(scoreRec, 0.1f, 1000, borderThickness, BLACK);

	std::string scoreTxt = "Score:";
	float fontSize = 45;
	float textX = scoreRec.x + scoreRec.width * 0.1f;
	float textY = (scoreRec.height - fontSize) / 4.0f + scoreRec.y;
	DrawText(scoreTxt.c_str(), textX, textY, fontSize, BLACK);

	std::string scoreValue = std::to_string(model.score);
	std::string scoreValueText = "";
	for (int i = 0; i < (8 - scoreValue.length()); i++) {
		scoreValueText += "0";
	}
	scoreValueText += scoreValue;
	textY = 3.0f *(scoreRec.height - fontSize) / 4.0f + scoreRec.y;
	DrawText(scoreValueText.c_str(), textX, textY, fontSize, BLACK);
}

void View::drawNextBlocks(GameModel& model) {
	Rectangle border = getGameBorderRect();

	float nRecDim = border.x / 2.0f;
	Rectangle nRec = { border.x + border.width, border.y, nRecDim, nRecDim };
	drawBlockPreview(nRec, model.nextBlock);

	float smallRecDim = nRecDim * 0.75f;
	Rectangle nnRec = { nRec.x, nRec.y + nRec.height, smallRecDim, smallRecDim };
	drawBlockPreview(nnRec, model.nnBlock);

	Rectangle nnnRec = { nRec.x, nnRec.y + nnRec.height, smallRecDim, smallRecDim };
	drawBlockPreview(nnnRec, model.nnnBlock);
}

void View::drawHeldBlock(GameModel& model) {
	Rectangle border = getGameBorderRect();
	float heldRecDim = border.height / 5.0f;
	Rectangle heldRec = {border.x - heldRecDim, border.y, heldRecDim, heldRecDim};
	if (model.held != std::nullopt) {
		drawBlockPreview(heldRec, model.held.value());
	}
	else {
		DrawRectangleRounded(heldRec, 0.1f, 1000, blockColours[0]);
		DrawRectangleRoundedLinesEx(heldRec, 0.1f, 1000, borderThickness, BLACK);
	}
}

void View::drawBlockPreview(Rectangle rec, Block block) {
	DrawRectangleRounded(rec, 0.1f, 1000, blockColours[0]);
	DrawRectangleRoundedLinesEx(rec, 0.1f, 1000, borderThickness, BLACK);
	std::vector<Position> tiles = block.cells[3];
	
	float tileX = 0;
	float tileY = 0;

	switch (block.id) {
		case 3:
			tileX = (rec.width - 4 * miniCellSize) / 2.0f + rec.x;
			tileY = (rec.height - 3 * miniCellSize) / 2.0f + rec.y;
			break;
		case 4:
			tileX = (rec.width - 2 * miniCellSize) / 2.0f + rec.x;
			tileY = (rec.height - 2 * miniCellSize) / 2.0f + rec.y;
			break;
		default:
			tileX = (rec.width - 3 * miniCellSize) / 2.0f + rec.x;
			tileY = (rec.height - 2 * miniCellSize) / 2.0f + rec.y;
			break;
	}

	for (Position tile : tiles) {
		DrawRectangle(tileX + tile.x * miniCellSize, tileY + tile.y * miniCellSize, miniCellSize, miniCellSize, blockColours[block.id]);
	}
}

void View::drawLinesTillNextLevel(GameModel& model) {
	Rectangle border = getGameBorderRect();

	float barRecWidth = border.x / 8.0f;
	float barRecHeight = border.height * 0.8f;
	Rectangle barRec = { border.x - barRecWidth, border.y + (border.height - barRecHeight), barRecWidth, barRecHeight };

	DrawRectangleRounded(barRec, 0.5f, 1000, blockColours[0]);

	float linesBarHeight = barRec.height - model.linesTillNextLevel * barRec.height / 10.0f;
	Rectangle linesBar = { barRec.x, barRec.y + (barRec.height - linesBarHeight), barRec.width, linesBarHeight };
	DrawRectangleRounded(linesBar, 0.5f, 1000, GREEN);

	DrawRectangleRoundedLinesEx(barRec, 0.5f, 1000, borderThickness, BLACK);

	for (int i = 1; i < 10; i++) {
		Vector2 leftPoint = { barRec.x, barRec.y + i * barRec.height / 10.0f };
		Vector2 rightPoint = { barRec.x + barRec.width, barRec.y + i * barRec.height / 10.0f };
		DrawLineEx(leftPoint, rightPoint, borderThickness, BLACK);
	}
}

void View::drawGameState(GameModel& model) {
	Rectangle border = getGameBorderRect();
	Rectangle gameStateRec = { border.x, border.y - border.height / 10.0f, border.width, border.height / 10.0f};

	DrawRectangleRounded(gameStateRec, 0.5f, 1000, blockColours[0]);
	std::string statusText = "";
	int fontSize = 40;

	switch (model.gameState) {
	case GameModel::GameState::GAME_START:
		statusText = "SPACE TO BEGIN";
		break;
	case GameModel::GameState::PLAYING:
		statusText = "PLAYING";
		break;
	case GameModel::GameState::LOST:
		statusText = "LOST! R TO RESET";
		break;
	case GameModel::GameState::PAUSED:
		statusText = "PAUSED";
		break;
	}

	float textX = (gameStateRec.width - MeasureText(statusText.c_str(), fontSize)) / 2.0f + gameStateRec.x;
	float textY = (gameStateRec.height - fontSize) / 2.0f + gameStateRec.y;
	DrawText(statusText.c_str(), textX, textY, fontSize, BLACK);

	DrawRectangleRoundedLinesEx(gameStateRec, 0.5f, 1000, borderThickness, BLACK);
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