#pragma once

#include <vector>

class GameModel {
	public:
		// Game Model Data
		static constexpr int boardWidth = 10;
		static constexpr int boardHeight = 20;
		float cellSize = 20.0f;

		std::vector<std::vector<int>> gameBoard;

		// Game Model Functions
		void initBoardData();
	private:
};