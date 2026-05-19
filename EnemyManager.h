#pragma once
#include "EnemyTypes.h"


class EnemyManager {
	Enemy** enemies;
	int totalEnemies;
	int currentEnemy;

public:
	EnemyManager(TextureManager* tex, AudioManager* aud, Level* lvl) {
		enemies = new Enemy * [20];
		for (int i = 0; i < 20; i++) {
			enemies[i] = nullptr;
		}

		currentEnemy = 0;
		totalEnemies = 20;

		int lvlSize = lvl->getSize();

		for (int i = 0; i < lvlSize; i++) {

			Block** blocks = lvl->getChunks()[i]->getBlocks();

			for (int j = 0; j < Global::CHUNK_ROWS(); j++) {
				for (int k = 0; k < Global::CHUNK_COLS(); k++) {

					if (blocks[j][k].getType() >= 50) {
						cout << "ENEMY: ";
						Position2f pos{ 0, 0 };

						if (blocks[j][k].getType() == 50) {
							pos.x = (i * 640) + (k * 64);
							pos.y = ((j - 1) * 64) + 8;

							enemies[currentEnemy++] = new CrabMeat(tex, aud, pos);
							cout << "crab" << endl;
						}
						else if (blocks[j][k].getType() == 51) {
							pos.x = (i * 640) + (k * 64);
							pos.y = ((j - 1) * 64) + 8;

							enemies[currentEnemy++] = new BuzzBomber(tex, aud, pos);
							cout << "Buzz" << endl;
						}
						else if (blocks[j][k].getType() == 52) {
							pos.x = (i * 640) + (k * 64);
							pos.y = ((j - 1) * 64);

							enemies[currentEnemy++] = new BatBrain(tex, aud, pos);
							cout << "Bat" << endl;
						}
						else if (blocks[j][k].getType() == 53) {
							pos.x = (i * 640) + (k * 64);
							pos.y = ((j - 1) * 64) + 38;

							enemies[currentEnemy++] = new MotoBug(tex, aud, pos);
							cout << "Moto" << endl;
						}
					}
				}
			}
		}

		if (lvl->getLevelNum() == 4) {
			enemies[currentEnemy++] = new EggStinger(tex, aud);
		}
	}

	void update(CharacterManager* cm, float scroll, ProjectileManager* pm, Level* lvl) {
		for (int i = 0; i < currentEnemy; ) {
			enemies[i]->update(cm->getCurrentCharacter(), pm, scroll * 2, lvl);
			enemies[i]->damageManagement(cm, scroll * 2);

			if (enemies[i]->getWidth() == 76) {
				enemies[i]->handleSpikeCollision(cm, pm, scroll, lvl);
			}

			if (!enemies[i]->getStatus()) {
				delete enemies[i];

				//Shift remaining elements
				for (int j = i; j < currentEnemy - 1; ++j) {
					enemies[j] = enemies[j + 1];
				}

				enemies[currentEnemy - 1] = nullptr;
				currentEnemy--;
			}
			else {
				i++;
			}
		}
	}


	void draw(RenderWindow& window, float scroll) {
		for (int i = 0; i < currentEnemy; i++) {
			enemies[i]->draw(window, scroll * 2);
		}
	}

	~EnemyManager() {
		if (enemies) {
			for (int i = 0; i < currentEnemy; i++) {
				delete enemies[i];
			}
		}
		delete[] enemies;
	}
};
