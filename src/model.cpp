#include "model.h"
#include "view.h"

void GameModel::initBoardData() {
	cellSize = View::windowH() / boardHeight;
	gameBoard.assign(boardWidth, std::vector<int>(boardHeight, 0));
}