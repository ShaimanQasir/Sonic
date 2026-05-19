#pragma once
#include <iostream>
#include "chunk.h"
using namespace std;
using namespace sf;

class Level {
	int size;
	Chunk** chunks;
	Sprite background;
	int levelNum;

public:
	Level(int levelNum, TextureManager* tex, int* seq = nullptr);
	~Level();

	int getSize() const;
	Chunk** getChunks() const;
	int getLevelNum();

	void setSize(int s);
	void setChunks(Chunk** ch);

	void draw(RenderWindow& window, float scroll);
	void update();

	int* getSequence();
};

Level::Level(int levelNum, TextureManager* tex, int* seq) : levelNum(levelNum) {
	if (levelNum == 1) {
		size = 20;
		chunks = new Chunk * [size];
		for (int i = 0; i < size; i++) {
			Chunk* prev = nullptr;
			if (i != 0) {
				prev = chunks[i - 1];
			}
			chunks[i] = new Chunk(i, 0, levelNum, tex, prev, seq);
		}
	}
	else if (levelNum == 2) {
		size = 25;
		chunks = new Chunk * [size];
		for (int i = 0; i < size; i++) {
			Chunk* prev = nullptr;
			if (i != 0) {
				prev = chunks[i - 1];
			}
			chunks[i] = new Chunk(i, 0, levelNum, tex, prev, seq);
		}
	}
	else if (levelNum == 3) {
		size = 30;
		chunks = new Chunk * [size];
		for (int i = 0; i < size; i++) {
			chunks[i] = new Chunk(i, 0, levelNum, tex);
		}
	}
	else if (levelNum == 4) {
		size = 2;
		chunks = new Chunk * [size];
		for (int i = 0; i < size; i++) {
			chunks[i] = new Chunk(i, 0, levelNum, tex);
		}
	}
	else {
		size = 0;
		chunks = nullptr;
	}

	if (levelNum == 1)
		background.setTexture(tex->getTexture("Utilities/Level1BG.png"));
	else if (levelNum == 2)
		background.setTexture(tex->getTexture("Utilities/Level2BG.png"));
	else if (levelNum == 3 || levelNum == 4)
		background.setTexture(tex->getTexture("Utilities/Level3BG.png"));
	background.setPosition(0, 0);
}

Level::~Level() {
	if (chunks != nullptr) {
		for (int i = 0; i < size; i++) {
			delete chunks[i];
		}
		delete[] chunks;
	}
}

int* Level::getSequence() {
	int* seq = new int[size];
	for (int i = 0; i < size; i++) {
		seq[i] = chunks[i]->getVariant();
	}

	return seq;
}

int Level::getLevelNum() {
	return levelNum;
}

int Level::getSize() const {
	return size;
}

Chunk** Level::getChunks() const {
	return chunks;
}

void Level::setSize(int s) {
	size = s;
}

void Level::setChunks(Chunk** ch) {
	if (chunks != nullptr) {
		for (int i = 0; i < size; i++) {
			delete chunks[i];
		}
		delete[] chunks;
	}
	chunks = ch;
}

void Level::draw(RenderWindow& window, float scroll) {

	window.draw(background);

	for (int i = 0; i < size; i++) {
		chunks[i]->draw(window, scroll);
	}
}

void Level::update() {
	for (int i = 0; i < size; i++) {
		chunks[i]->update();
	}
}