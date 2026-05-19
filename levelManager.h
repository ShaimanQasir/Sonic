#pragma once
#include <iostream>
#include "level.h"

using namespace std;

struct ChunkSet {
	Chunk* previous;
	Chunk* current;
	Chunk* next;
};

class LevelManager {
	Level* level;
	int currentLevel;

public:
	LevelManager(int cl, TextureManager* tex, int* seq = nullptr);
	~LevelManager();

	int getCurrentLevel() const;
	Level* getLevel() const;
	void nextLevel(TextureManager* tex);
	Chunk* getChunkAt(int x);

	ChunkSet getChunksAt(int x);

	void saveData();

	void draw(RenderWindow& window, float scroll);
	void update();
};

LevelManager::LevelManager(int cl, TextureManager* tex, int* seq) {
	currentLevel = cl;
	level = new Level(currentLevel, tex, seq);
}

LevelManager::~LevelManager() {
	if (level)
		delete level;
}

void LevelManager::saveData() {
	ofstream out("SaveFiles/General.txt");
	out << currentLevel << endl;

	int* seq = level->getSequence();
	int size = level->getSize();
	for (int i = 0; i < size; i++) {
		out << seq[i] << endl;
	}

	delete[] seq;
}

int LevelManager::getCurrentLevel() const {
	return currentLevel;
}

Level* LevelManager::getLevel() const {
	return level;
}

void LevelManager::nextLevel(TextureManager* tex) {
	delete level;
	level = new Level(++currentLevel, tex);
}

void LevelManager::draw(RenderWindow& window, float scroll) {
	level->draw(window, scroll);
}

void LevelManager::update() {
	level->update();
}

ChunkSet LevelManager::getChunksAt(int x) {
	ChunkSet chunks = { nullptr, nullptr, nullptr };

	if (!level) return chunks;

	Chunk** chunkArray = level->getChunks();
	int size = level->getSize();

	if (x > 0)
		chunks.previous = chunkArray[x - 1];

	if (x >= 0 && x < size)
		chunks.current = chunkArray[x];

	if (x + 1 < size)
		chunks.next = chunkArray[x + 1];

	return chunks;
}
