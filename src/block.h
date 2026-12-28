#pragma once

#include <vector>
#include <map>
#include "position.h"

class Block {
	public:
		Block();
		int id;
		std::map<int, std::vector<Position>> cells;
		int rotationState;

		int xOffset;
		int yOffset;

		void move(int x, int y);
		std::vector<Position> getCellPositions();

		void rotateLeft();
		void rotateRight();

		void resetOffset();
};