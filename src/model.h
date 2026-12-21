#pragma once

#include <vector>

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;

		std::vector<std::vector<int>> gameBoard;

		// Game Model Functions
		void initBoardData();
	private:
};