#pragma once

#include <vector>
#include <random>
#include "blocks.h"

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;

		std::vector<std::vector<int>> gameBoard;

		Block block = IBlock();
		Block nextBlock;

		std::vector<Block> blocks = { LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };

		// Game Model Functions
		void initBoardData();
		Block getRandomBlock();

		void moveBlockLeft();
		void moveBlockRight();
		void moveBlockDown();

		void rotateBlockLeft();
		void rotateBlockRight();

		bool isBlockOutOfBounds();

	private:
		bool isCellOutOfBounds(int x, int y);
		bool isBlockOutOfBoundsLeft();
};