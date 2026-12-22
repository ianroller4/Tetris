#include "model.h"

void GameModel::initBoardData() {
	gameBoard.assign(B_WIDTH, std::vector<int>(B_HEIGHT, 0));
	block = getRandomBlock();
	nextBlock = getRandomBlock();
}

Block GameModel::getRandomBlock() {
	if (blocks.empty()) {
		blocks = { LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };
	}
	int randIndex = rand() % blocks.size();
	Block randBlock = blocks[randIndex];
	blocks.erase(blocks.begin() + randIndex);
	return randBlock;
}