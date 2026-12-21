#include "model.h"

void GameModel::initBoardData() {
	gameBoard.assign(B_WIDTH, std::vector<int>(B_HEIGHT, 0));
}