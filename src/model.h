#pragma once

#include <vector>
#include <random>
#include "blocks.h"
#include <optional>
#include <algorithm>
#include <cstdlib>
#include <ctime>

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

		Block ghostBlock;

		std::optional<Block> held = std::nullopt;

		std::vector<Block> blocks = { LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };

		int timeCounter = 0;
		int timeCountMax = 60;

		int level = 1;
		int score = 0;
		int linesTillNextLevel = 10;

		enum class GameState { PLAYING, LOST, PAUSED, GAME_START };
		GameState gameState = GameState::GAME_START;

		// Game Model Functions
		void initBoardData();

		void resetGame();

		void pauseGame();

		Block getRandomBlock();

		void moveBlockLeft();
		void moveBlockRight();
		void moveBlockDown();
		void dropBlock();

		void rotateBlockLeft();
		void rotateBlockRight();

		void hold();

		void progressiveDown();

	private:
		bool isCellEmpty(int x, int y);
		bool isBlockOutOfBounds(Block blk);
		bool isCellOutOfBounds(int x, int y);
		bool isBlockOutOfBoundsLeft();
		bool isBlockColliding(Block blk);
		bool isBlockCollidingLeft();
		void LockBlock();
		
		int clearFullRows();
		bool isRowFull(int row);
		void clearRow(int row);
		void moveRowDown(int row, int numRows);

		void updateScore(int numCleared);
		void updateLevel(int numCleared);

		void updateGhostBlock();
};