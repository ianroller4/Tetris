#include "model.h"

void GameModel::initBoardData() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	gameBoard.assign(B_WIDTH, std::vector<int>(B_HEIGHT, 0));
	block = getRandomBlock();
	nextBlock = getRandomBlock();
	nnBlock = getRandomBlock();
	nnnBlock = getRandomBlock();

	ghostBlock = block;
}

void GameModel::resetGame() {
	blocks = { LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };
	gameState = GameState::GAME_START;
	timeCounter = 0;
	timeCountMax = 60;
	level = 1;
	score = 0;
	linesTillNextLevel = 10;
	held = std::nullopt;
	initBoardData();
}

void GameModel::pauseGame() {
	if (gameState == GameState::PAUSED) {
		gameState = GameState::PLAYING;
	}
	else {
		gameState = GameState::PAUSED;
	}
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

void GameModel::moveBlockLeft() {
	if (gameState == GameState::PLAYING) {
		block.move(-1, 0);
		if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
			block.move(1, 0);
		}
	}
}

void GameModel::moveBlockRight() {
	if (gameState == GameState::PLAYING) {
		block.move(1, 0);
		if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
			block.move(-1, 0);
		}
	}
}

void GameModel::moveBlockDown() {
	if (gameState == GameState::PLAYING) {
		block.move(0, 1);
		if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
			block.move(0, -1);
			LockBlock();
		}
	}
}

void GameModel::dropBlock() {
	if (gameState == GameState::PLAYING) {
		while (true) {
			block.move(0, 1);
			if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
				block.move(0, -1);
				break;
			}
		}
		LockBlock();
	}
}

void GameModel::rotateBlockLeft() {
	if (gameState == GameState::PLAYING) {
		block.rotateLeft();
		// Right now if colliding it just prevents the rotation
		// ADD KICKING
		if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
			rotateBlockRight();
		}
	}
}

void GameModel::rotateBlockRight() {
	if (gameState == GameState::PLAYING) {
		block.rotateRight();

		// Right now if colliding it just prevents the rotation
		// ADD KICKING
		if (isBlockOutOfBounds(block) || isBlockColliding(block)) {
			rotateBlockLeft();
		}
	}
}

void GameModel::hold() {
	if (held == std::nullopt) {
		held = block;
		block = nextBlock;
		held.value().rotationState = 3;
		block.rotationState = 3;
		ghostBlock = block;
		if (isBlockColliding(block)) {
			gameState = GameState::LOST;
		}
		nextBlock = nnBlock;
		nnBlock = nnnBlock;
		nnnBlock = getRandomBlock();
		held.value().resetOffset();
	}
	else {
		Block temp = block;
		block = held.value();
		ghostBlock = block;
		held = temp;
		held.value().resetOffset();
		held.value().rotationState = 3;
		block.rotationState = 3;
	}
	timeCounter = 0;
}

bool GameModel::isBlockOutOfBounds(Block blk) {
	std::vector<Position> tiles = blk.getCellPositions();

	for (Position tile : tiles) {
		if (isCellOutOfBounds(tile.x, tile.y)) {
			return true;
		}
	}
	return false;
}

bool GameModel::isCellOutOfBounds(int x, int y) {
	if (x >= 0 && x < B_WIDTH && y >= 0 && y < B_HEIGHT) {
		return false;
	}

	return true;
}

bool GameModel::isBlockOutOfBoundsLeft() {
	std::vector<Position> tiles = block.getCellPositions();

	for (Position tile : tiles) {
		if (tile.x < 0) {
			return true;
		}
	}
	return false;
}

bool GameModel::isCellEmpty(int x, int y) {
	if (gameBoard[x][y] == 0) {
		return true;
	}
	return false;
}

void GameModel::progressiveDown() {
	if (gameState == GameState::PLAYING) {
		timeCounter++;
		if (timeCounter == timeCountMax) {
			timeCounter = 0;
			moveBlockDown();
		}
		updateGhostBlock();
	}
}

void GameModel::updateGhostBlock() {
	ghostBlock.xOffset = block.xOffset;
	ghostBlock.yOffset = block.yOffset;
	ghostBlock.rotationState = block.rotationState;

	while (true) {
		ghostBlock.move(0, 1);
		if (isBlockOutOfBounds(ghostBlock) || isBlockColliding(ghostBlock)) {
			ghostBlock.move(0, -1);
			break;
		}
	}
}

bool GameModel::isBlockColliding(Block blk) {
	std::vector<Position> tiles = blk.getCellPositions();
	for (Position tile : tiles) {
		if (!isCellEmpty(tile.x, tile.y)) {
			return true;
		}
	}
	return false;
}

bool GameModel::isBlockCollidingLeft() {
	//std::vector<Position> tiles = block.getCellPositions();

	//for (Position tile : tiles) {

	//}
	return false;
}

void GameModel::LockBlock() {
	if (gameState == GameState::PLAYING) {
		std::vector<Position> tiles = block.getCellPositions();
		for (Position tile : tiles) {
			gameBoard[tile.x][tile.y] = block.id;
		}
		block = nextBlock;
		ghostBlock = block;
		if (isBlockColliding(block)) {
			gameState = GameState::LOST;
		}
		nextBlock = nnBlock;
		nnBlock = nnnBlock;
		nnnBlock = getRandomBlock();
		int rowsCleared = clearFullRows();
		updateScore(rowsCleared);
		updateLevel(rowsCleared);
	}
}

bool GameModel::isRowFull(int row) {
	for (int i = 0; i < B_WIDTH; i++) {
		if (gameBoard[i][row] == 0) {
			return false;
		}
	}
	return true;
}

void GameModel::clearRow(int row) {
	for (int i = 0; i < B_WIDTH; i++) {
		gameBoard[i][row] = 0;
	}
}

void GameModel::moveRowDown(int row, int numRows) {
	for (int i = 0; i < B_WIDTH; i++) {
		gameBoard[i][row + numRows] = gameBoard[i][row];
		gameBoard[i][row] = 0;
	}
}

int GameModel::clearFullRows() {
	int completed = 0;

	for (int i = B_HEIGHT - 1; i >= 0; i--) {
		if (isRowFull(i)) {
			clearRow(i);
			completed++;
		}
		else if (completed > 0) {
			moveRowDown(i, completed);
		}
	}
	return completed;
}

void GameModel::updateScore(int numCleared) {
	int basePointValue = 0;
	switch (numCleared) {
		case 1:
			basePointValue = 100;
			break;
		case 2:
			basePointValue = 300;
			break;
		case 3:
			basePointValue = 500;
			break;
		case 4:
			basePointValue = 800;
			break;
	}

	score += basePointValue * level;
}

void GameModel::updateLevel(int numCleared) {
	linesTillNextLevel -= numCleared;
	if (linesTillNextLevel <= 0) {
		level++;
		linesTillNextLevel = 10 + linesTillNextLevel;
	}
	timeCountMax = std::clamp(60 - (level - 1) * 5, 10, 60);
}