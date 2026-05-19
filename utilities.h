#pragma once
#include <iostream>
#include <fstream>
using namespace std;

struct Position2f {
    float x;
    float y;
};

struct BlockIndex {
    int chunkIndex;
    int blockX, blockY;
};

BlockIndex getBlockIndexFromPosition(Position2f pos) {
    int blocksPerChunkX = 10;
    int blocksPerChunkY = 14;
    int blockSize = 64;
    int blocksPerChunk = blocksPerChunkX * blocksPerChunkY;

    int blockX_world = pos.x / blockSize;
    int blockY_world = pos.y / blockSize;

    int chunkIndex = blockX_world / blocksPerChunkX;
    int blockX = blockX_world % blocksPerChunkX;
    int blockY = blockY_world % blocksPerChunkY;

    return { chunkIndex, blockX, blockY };
}

struct LeaderFrameSnapshot {
	float x;
	float y;
	int state;
	bool onGround;
	int direction;
};

class FollowMechanic {
private:
	LeaderFrameSnapshot buffer[50];
	int bufferNum;
	int bufferIndex;

public:
	FollowMechanic() : bufferIndex(0), bufferNum(50) {
		for (int i = 0; i < bufferNum; i++) {
			buffer[i] = { 0.0f, 0.0f, 0, true, 1 };
		}
	}

	void saveData(ofstream& out) {
		out << bufferNum << " "
			<< bufferIndex << "\n";

		for (int i = 0; i < bufferNum; i++) {
			out << buffer[i].x << " "
				<< buffer[i].y << " "
				<< buffer[i].state << " "
				<< ((buffer[i].onGround) ? '1' : '0') << " "
				<< buffer[i].direction << "\n";
		}
	}

	void loadData(std::ifstream& in) {
		in >> bufferNum >> bufferIndex;

		for (int i = 0; i < bufferNum; i++) {
			int onGroundInt;
			in >> buffer[i].x >> buffer[i].y >> buffer[i].state >> onGroundInt >> buffer[i].direction;
			buffer[i].onGround = (onGroundInt == 1);
		}
	}


	void updateBuffer(float x, float y, int state, bool onGround, int dir) {
		buffer[bufferIndex] = { x, y, state, onGround, dir };
		bufferIndex = (bufferIndex + 1) % bufferNum;
	}

	LeaderFrameSnapshot getDelayedSnapshot(int framesBehind) const {
		int delayIndex = (bufferIndex - framesBehind + bufferNum) % bufferNum;
		return buffer[delayIndex];
	}

};

