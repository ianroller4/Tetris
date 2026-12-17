#pragma once

#include <vector>

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;
		float cellSize = 20.0f;

		static constexpr float TOP = 0.0f;
		static constexpr float LEFT = 0.0f;

		std::vector<std::vector<int>> gameBoard;

		// Game Model Functions
		void initBoardData();
	private:
};