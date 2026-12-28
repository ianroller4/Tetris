#pragma once

#include "raylib.h"
#include "model.h"
#include "block.h"
#include <vector>
#include "position.h"
#include <string>

class View {
public:
	float cellSize = 20.0f;
	float miniCellSize = 20.0f;

	float top = 0.0f;
	float left = 0.0f;

	float borderThickness = 10;

	Color bgColor = { 4, 0, 50, 255 };

	Color blockColours[8] = { 
		{79, 79, 79, 255},
		{240, 160, 0, 255},
		{0, 0, 240, 255},
		{0, 255, 255, 255},
		{255, 255, 0, 255},
		{0, 240, 0, 255},
		{160, 0, 240, 255},
		{240, 0, 0, 255}
	};
	Color ghostColours[8] = {
		{ 79, 79, 79, 255 },
		{ 240, 160, 0, 64 },
		{ 0, 0, 240, 64 },
		{ 0, 255, 255, 64 },
		{ 255, 255, 0, 64 },
		{ 0, 240, 0, 64 },
		{ 160, 0, 240, 64 },
		{ 240, 0, 0, 64 }
	};

	void initView();

	// Main Draw
	void draw(GameModel& model);

	// Section Draws
	void drawGameBoard(GameModel& model);
	void drawGameBoardBorder();
	void drawGameLines(GameModel& model);
	
	void drawCurrentBlock(Block block);
	void drawGhostBlock(Block block);

	void drawLevel(GameModel& model);
	void drawScore(GameModel& model);
	void drawNextBlocks(GameModel& model);
	void drawHeldBlock(GameModel& model);
	void drawBlockPreview(Rectangle rec, Block block);
	void drawLinesTillNextLevel(GameModel& model);

	void drawGameState(GameModel& model);

	// Drawing Helpers
	Rectangle getCellRect(int x, int y);
	Rectangle getGameBorderRect();

	static int windowW();
	static int windowH();
};