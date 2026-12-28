#pragma once

#include <vector>
#include <random>
#include "blocks.h"
#include <optional>
#include <algorithm>

class GameModel {
	public:
		// Game Model Data
		static constexpr int B_WIDTH = 10;
		static constexpr int B_HEIGHT = 20;

		std::vector<std::vector<int>> gameBoard;

		Block block = IBlock();
		Block nextBlock;
		Block nnBlock;
		Block nnnBlock;

		std::optional<Block> held = std::nullopt;

		std::vector<Block> blocks = { LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };

		int timeCounter = 0;
		int timeCountMax = 60;

		int level = 1;
		int score = 0;
		int linesCleared = 0;

		enum class GameState { PLAYING, LOST, PAUSED, GAME_START };
		GameState gameState = GameState::PLAYING;

		// Game Model Functions
		void initBoardData();

		void resetGame();

		Block getRandomBlock();

		void moveBlockLeft();
		void moveBlockRight();
		void moveBlockDown();
		void dropBlock();

		void rotateBlockLeft();
		void rotateBlockRight();

		void hold();

		bool isBlockOutOfBounds();

		void progressiveDown();

		bool isCellEmpty(int x, int y);

		int clearFullRows();

	private:
		bool isCellOutOfBounds(int x, int y);
		bool isBlockOutOfBoundsLeft();
		bool isBlockColliding();
		bool isBlockCollidingLeft();
		void LockBlock();
		
		bool isRowFull(int row);
		void clearRow(int row);
		void moveRowDown(int row, int numRows);

		void updateScore(int numCleared);
		void updateLevel(int numCleared);
};