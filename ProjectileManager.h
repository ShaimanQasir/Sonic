#pragma once
#include "Projectile.h"

class ProjectileManager {
	Projectile** projectiles;
	int total;
	int current;

public:
	ProjectileManager() {
		total = 20;
		current = 0;

		projectiles = new Projectile * [total];
		for (int i = 0; i < 20; i++) {
			projectiles[i] = nullptr;
		}
	}

	void addProjectile(TextureManager* tex, AudioManager* aud, Position2f i_pos, Position2f t_pos) {
		projectiles[current++] = new Projectile(tex, aud, i_pos, t_pos);
	}

	void update(CharacterManager* cm, float scroll) {
		for (int i = 0; i < current; ) {
			projectiles[i]->update(scroll * 2);

			IntRect Bbox = projectiles[i]->getBoundingBox();
			Bbox.left = Bbox.left - scroll * 2;
			
			bool isCollision = isColliding(cm->getCurrentCharacter()->getBoundingBox(), Bbox);
			/*cout << "--------- " << i << " -----------" << endl;
			cout << "Pl: " << cm->getCurrentCharacter()->getBoundingBox().left << endl;
			cout << "Pr: " << projectiles[i]->getBoundingBox().left << endl;*/

			if (isCollision && cm->getCurrentCharacter()->getState() != 3) {
				cm->takeDamage();
				projectiles[i]->deactivate();
			}

			if (!(projectiles[i]->getStatus())) {
				delete projectiles[i];

				for (int j = i; j < current - 1; j++) {
					projectiles[j] = projectiles[j + 1];
				}

				projectiles[current - 1] = nullptr;
				current--;
			}
			else {
				i++;
			}
		}
	}

	void draw(RenderWindow& window, float scroll) {
		for (int i = 0; i < current; i++) {
			projectiles[i]->draw(window, scroll * 2);
		}
	}

	~ProjectileManager() {
		for (int i = 0; i < current; i++) {
			delete projectiles[i];
		}
		delete[] projectiles;
	}
};
