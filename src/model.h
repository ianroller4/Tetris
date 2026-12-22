#pragma once

#include <vector>
#include "blocks.h"

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;

		std::vector<std::vector<int>> gameBoard;

		Block block = IBlock();

		// Game Model Functions
		void initBoardData();
	private:
};