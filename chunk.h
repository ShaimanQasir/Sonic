#pragma once
#include <iostream>
#include "utilities.h"
#include <fstream>
#include "globalDependencies.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <string>
#include "block.h"
using namespace std;
using namespace sf;

class Chunk {
private:
	Block** blocks;
	int level;
	int variant;
	int region;
	Position2f position;
	Chunk* previous;

public:
	Chunk(float x, float y, int level, TextureManager* tex, Chunk* prev = nullptr, int* seq = nullptr);
	~Chunk();

	Position2f getPosition() const;
	int getLevel() const;
	Block** getBlocks() const;
	int getVariant() const;

	void setPosition(Position2f pos);
	void setType(int level);

	void draw(RenderWindow& window, float scroll);
	void update();
};

Chunk::Chunk(float x, float y, int level, TextureManager* tex, Chunk* prev, int* seq) : position{ x, y }, level(level), previous(prev) {

	blocks = new Block * [Global::CHUNK_ROWS()];
	for (int i = 0; i < Global::CHUNK_ROWS(); i++) {
		blocks[i] = new Block[Global::CHUNK_COLS()];
	}

	srand(time(0));

	//cout << rand() << endl;

	string path = "Data/level_";
	if (level == 3) {
		path += to_string(level);
	}
	else if (level == 4) {
		path += to_string(level);
	}
	else {
		path += "1";
	}

	int div = (level == 1) ? 7 : (level == 2) ? 9 : 10;
	region = 1 + position.x / div;
	//cout << region << endl;

	path += "/chunk_" + to_string(region) + "_";

	variant = x;

	if (previous && !seq) {
		int previousVariant = previous->getVariant();

		if (region == 1) {
			switch (previousVariant) {
			case 0:
				variant = rand() % 4 + 1;
				if (variant == 3) variant = 1;
				break;
			case 1:
				variant = rand() % 3 + 2;
				if (variant == 4) variant = 5;
				break;
			case 2:
				variant = rand() % 2 + 7;
				break;
			case 3:
				variant = rand() % 3 + 4;
				if (variant == 6) variant = 9;
				break;
			case 4:
				variant = rand() % 2 + 5;
				break;
			case 5:
				variant = rand() % 2 + 6;
				break;
			case 6:
				variant = rand() % 2 + 7;
				break;
			case 7:
				variant = 8;
				break;
			case 8:
				variant = 9;
				break;
			case 9:
				variant = 1;
				break;
			}
		}
		else if (region == 2) {
			if ((previous->getPosition().x == 6 && level == 1)
				|| (previous->getPosition().x == 8 && level == 2)
				|| (previous->getPosition().x == 9 && level == 3)) previousVariant = -1;

			switch (previousVariant) {
			case -1:
				variant = 5;
				break;
			case 1:
				variant = rand() % 2 + 2;
				break;
			case 2:
				variant = rand() % 2 + 6;
				if (variant == 6) variant = 9;
				break;
			case 3:
				variant = 4;
				break;
			case 4:
				variant = 7;
				break;
			case 5:
				variant = rand() % 2 + 4;
				if (variant == 5) variant = 6;
				break;
			case 6:
				variant = 3;
				break;
			case 7:
				variant = rand() % 2 + 1;
				break;
			case 8:
				variant = rand() % 2 + 1;
				if (variant == 2) variant = 9;
				break;
			case 9:
				variant = rand() % 2 + 2;
				if (variant == 3) variant = 5;
				break;
			}
		}
		else if (region == 3) {
			if ((previous->getPosition().x == 6 && level == 1)
				|| (previous->getPosition().x == 8 && level == 2)
				|| (previous->getPosition().x == 9 && level == 3)) previousVariant = -1;
			switch (previousVariant) {
			case -1:
				variant = 1;
				break;
			case 1:
				variant = rand() % 2 + 2;
				break;
			case 2:
				variant = 4;
				break;
			case 3:
				variant = 4;
				break;
			case 4:
				variant = rand() % 2 + 2;
				break;
			}

			if (level == 1 && position.x == 19 || level == 2 && position.x == 24) variant = 5;
		}
	}

	else if (level == 3) {
		variant %= 10;
	}

	if (variant > 5 && region == 3 && level != 3) variant = 2;

	if (seq) {
		variant = seq[(int)x];
	}

	cout << variant << endl;

	path += to_string((int)variant) + ".txt";
	ifstream input(path);

	if (!input.is_open()) {
		cout << path << endl;
		exit(0);
	}

	int t = 0;
	for (int i = 0; i < Global::CHUNK_ROWS(); i++) {
		for (int j = 0; j < Global::CHUNK_COLS(); j++) {
			input >> t;
			blocks[i][j].initialize(t, tex, level);
		}
	}

	input.close();
}

Chunk::~Chunk() {
	for (int i = 0; i < Global::CHUNK_ROWS(); i++) {
		delete[] blocks[i];
	}
	delete[] blocks;
}

Position2f Chunk::getPosition() const {
	return position;
}

int Chunk::getLevel() const {
	return level;
}

int Chunk::getVariant() const {
	return variant;
}

Block** Chunk::getBlocks() const {
	return (Block**)blocks;
}

void Chunk::setPosition(Position2f pos) {
	position = pos;
}

void Chunk::setType(int level) {
	this->level = level;
}

void Chunk::draw(RenderWindow& window, float scroll) {
	for (int i = 0; i < Global::CHUNK_ROWS(); i++) {
		for (int j = 0; j < Global::CHUNK_COLS(); j++) {
			if (blocks[i][j].getType() != 0) {
				int blockX = (position.x * Global::CHUNK_COLS() + j) * Global::BLOCK_SIZE() - scroll;
				int blockY = (position.y * Global::CHUNK_ROWS() + i) * Global::BLOCK_SIZE();
				blocks[i][j].draw(window, blockX, blockY, scroll);
			}
		}
	}
}

void Chunk::update() {
	for (int i = 0; i < Global::CHUNK_ROWS(); i++) {
		for (int j = 0; j < Global::CHUNK_COLS(); j++) {
			blocks[i][j].update();
		}
	}
}
