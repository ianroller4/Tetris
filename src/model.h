#pragma once

#include <vector>
#include "blocks.cpp"

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;

		std::vector<std::vector<int>> gameBoard;

		LBlock block = LBlock();

		// Game Model Functions
		void initBoardData();
	private:
};