#include "model.h"
#include "view.h"

void GameModel::initBoardData() {
	cellSize = View::windowH() / B_HEIGHT;
	gameBoard.assign(B_WIDTH, std::vector<int>(B_HEIGHT, 0));
}