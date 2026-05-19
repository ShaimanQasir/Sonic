#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "animation.h"
#include "textureManager.h"
#include <stdlib.h>
#include <ctime>
using namespace std;

class Block {
	int type;
	Animation animation;
	Sprite sprite;
	bool set;

public:
	Block() : animation(64, 64, 100) {
		type = 0;
		set = false;
	}

	void initialize(int type, TextureManager* tex, int level) {
		this->type = type;
		if (type == 1 || type == 6 || type == 9) {
			if (level == 1) {
				int variant = rand() % 6 + 1;
				Texture& texture = tex->getTexture("Tiles/Brick_1_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 2) {
				int variant = rand() % 4 + 1;
				Texture& texture = tex->getTexture("Tiles/Snow_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 3 || level == 4) {
				int variant = rand() % 3 + 1;
				Texture& texture = tex->getTexture("Tiles/Ground_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
		}
		else if (type == 2) {
			if (level == 1) {
				int variant = rand() % 2 + 1;
				Texture& texture = tex->getTexture("Tiles/Brick_2_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 2) {
				int variant = rand() % 3 + 1;
				Texture& texture = tex->getTexture("Tiles/Glacier_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 3) {
				Texture& texture = tex->getTexture("Tiles/Decor_1.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
		}
		else if (type == 12) {
			if (level == 1) {
				Texture& texture = tex->getTexture("Tiles/BreakBrick.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 2) {
				Texture& texture = tex->getTexture("Tiles/BreakGlacier.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 3) {
				Texture& texture = tex->getTexture("Tiles/Break.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
		}
		else if (type == 3) {
			if (level == 1) {
				int variant = rand() % 2 + 1;
				Texture& texture = tex->getTexture("Tiles/Brick_3_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 2) {
				int variant = rand() % 3 + 1;
				Texture& texture = tex->getTexture("Tiles/Glacier_" + to_string(variant) + ".png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
			else if (level == 3) {
				Texture& texture = tex->getTexture("Tiles/Decor_2.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
			}
		}
		else if (type == 4) {
			Texture& texture = tex->getTexture("Tiles/Ring.png");
			animation.setTexture(texture);
			animation.setFrameCount(4);
			animation.setFrameDelay(80);
		}
		else if (type == 7) {
			Texture& texture = tex->getTexture("Tiles/Heart.png");
			animation.setTexture(texture);
			animation.setFrameCount(5);
			animation.setFrameDelay(125);
		}
		else if (type == 5) {
			Texture& texture = tex->getTexture("Tiles/Crystal.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 8) {
			Texture& texture = tex->getTexture("Tiles/Spikes.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 13) {
			int variant = rand() % 3 + 1;
			Texture& texture = tex->getTexture("Tiles/Machinery_" + to_string(variant) + ".png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 14) {
			Texture& texture = tex->getTexture("Tiles/Pillar.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 15) {
			Texture& texture = tex->getTexture("Tiles/Danger_1.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 16) {
			Texture& texture = tex->getTexture("Tiles/Danger_2.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
		}
		else if (type == 11) {
			Texture& texture = tex->getTexture("Tiles/PowerUp_RED.png");
			animation.setTexture(texture);
			animation.setFrameCount(4);
			animation.setFrameDelay(80);
		}
		else if (type == 17) {
			Texture& texture = tex->getTexture("Tiles/Post.png");
			animation.setTexture(texture);
			animation.setFrameCount(1);
			animation.setFrameDelay(80);
			animation.setLoop(false);
		}
		else if (type == 10) {
			if (level == 1) {
				Texture& texture = tex->getTexture("Tiles/trigger.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
				animation.setFrameDelay(80);
				animation.setHeight(320);
				animation.setLoop(false);
			}
			else {
				Texture& texture = tex->getTexture("Tiles/trigger1.png");
				animation.setTexture(texture);
				animation.setFrameCount(1);
				animation.setFrameDelay(80);
				animation.setHeight(320);
				animation.setLoop(false);
			}
		}
	}

	int getType() const {
		return type;
	}

	void activateAnimation() {
		animation.setFrameCount(9);
	}

	void setType(int type) {
		this->type = type;
	}

	void update() {
		if (type == 4 || type == 7 || type == 11 || type == 17 || type == 10)
			animation.update();
	}

	void draw(RenderWindow& window, int x, int y, float scroll) {
		if (type != 0 && x - scroll < 1300 && x - scroll > -100) {
			animation.applyToSprite(sprite);
			if (type == 17) {
				sprite.setScale(2.f, 2.f);
				sprite.setPosition(x - scroll - 64, y - 64);
			}
			else {
				sprite.setPosition(x - scroll, y);
			}
			window.draw(sprite);
		}
	}

	void postAnimation() {
		if (!set) {
			animation.setFrameCount(14);
			animation.setFrameDelay(40);
			animation.setCurrentFrame(0);
			animation.setLoop(false);
			cout << "SPIN" << endl;
			set = true;
		}
	}
};
