#include "block.h"

Block::Block() {
	this -> id = -1;
	this -> rotationState = 3;
	this -> xOffset = 0;
	this -> yOffset = 0;
}

void Block::move(int x, int y) {
	this -> xOffset += x;
	this -> yOffset += y;
}

std::vector<Position> Block::getCellPositions() {
	std::vector<Position> tiles = cells[rotationState];
	std::vector<Position> movedTiles;

	for (Position tile : tiles) {
		movedTiles.push_back(Position(tile.x + xOffset, tile.y + yOffset));
	}

	return movedTiles;
}

void Block::rotateLeft() {
	rotationState++;
	if (rotationState > 3) {
		rotationState = 0;
	}
}

void Block::rotateRight() {
	rotationState--;
	if (rotationState < 0) {
		rotationState = 3;
	}
}

void Block::resetOffset() {
	switch (this->id) {
		case 3:
			this->xOffset = 3;
			this->yOffset = -1;
			break;
		case 4:
			this->xOffset = 4;
			this->yOffset = 0;
			break;
		default:
			this->xOffset = 3;
			this->yOffset = 0;
			break;
	}
}