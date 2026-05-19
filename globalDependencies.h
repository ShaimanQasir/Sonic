#pragma once
#include <iostream>
using namespace std;

class Global {
public:
	static int& screenX() {
		static int value = 1200;
		return value;
	}

	static int& screenY() {
		static int value = 900;
		return value;
	}

	static int& CHUNK_ROWS() {
		static int value = 14;
		return value;
	}

	static int& CHUNK_COLS() {
		static int value = 10;
		return value;
	}

	static int& BLOCK_SIZE() {
		static int value = 64;
		return value;
	}
};