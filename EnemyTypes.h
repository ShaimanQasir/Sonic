#pragma once
#include "Enemy.h"
#include "levelManager.h"
#include "CharacterManager.h"
#include "ProjectileManager.h"

class CrabMeat : public CrawlingEnemy {
	int range;
	Clock cooldownTimer;
public:
	CrabMeat(TextureManager* tex, AudioManager* aud, Position2f pos) : CrawlingEnemy(tex, aud) {
		animation.setTexture(tex->getTexture("Enemies/Crabmeat.png"));
		animation.setFrameCount(10);
		animation.setFrameDelay(50);

		position = pos;
		range = 0;
		velocityX = 5.f;
		velocityY = 0.f;
		health = 4;
		direction = 1;

		//Bounding box

		boundingBox.left = position.x;
		boundingBox.top = position.y + 30;
		boundingBox.width = 120;
		boundingBox.height = 90;

		width = 50;
	}

	void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) {

		if (position.x - scroll < -100 || position.x - scroll > 1300) return;

		if (killed) return;
		updateAnimation();

		position.x += velocityX;
		range += velocityX;
		if (range <= 0 || range >= 500) {
			//direction *= -1;
			velocityX *= -1;
		}

		updateBoundingBox();

		if (cooldownTimer.getElapsedTime().asSeconds() > 5.f) {
			cooldownTimer.restart();
			Position2f start{ position.x + 70, position.y };
			Position2f end{ c->getPosition().x + scroll, c->getPosition().y };
			audioManager->getSound("Audio/Shot.wav").play();
			pm->addProjectile(textureManager, audioManager, start, end);
		}

		//cout << position.x << ", " << boundingBox.left << ", " << direction << endl;
	}

	void updateBoundingBox() {
		boundingBox.left = position.x;
		boundingBox.top = position.y + 30;
	}
};

class BuzzBomber : public FlyingEnemy {
	int rangeX;
	int rangeY;
	int state; //0 -> fly, 1-> transition, 2->fire
	Clock coolDownTimer;

public:
	BuzzBomber(TextureManager* tex, AudioManager* aud, Position2f pos) : FlyingEnemy(tex, aud), state(0) {
		animation.setTexture(tex->getTexture("Enemies/BuzzFly.png"));
		animation.setFrameCount(6);
		animation.setFrameDelay(50);
		animation.setWidth(50);
		animation.setHeight(30);

		position = pos;
		rangeX = 0;
		rangeY = 0;
		velocityX = 2.f;
		velocityY = 2.f;
		health = 4;
		direction = 1;

		//Bounding box
		boundingBox.left = position.x + 9;
		boundingBox.top = position.y;
		boundingBox.width = 138;
		boundingBox.height = 90;

		width = 50;
	}

	void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) {

		if (killed) return;

		if (!(position.x - scroll < 1500 && position.x - scroll > -300)) {
			return;
		}
		int prevState = 0;

		position.x += velocityX;
		position.y += velocityY;

		rangeX += velocityX;
		rangeY += velocityY;

		if (rangeX <= 0) {
			direction *= -1;
			velocityX *= -1;
			rangeX = 0;
		}
		if (rangeX >= 500) {
			direction *= -1;
			velocityX *= -1;
			rangeX = 500;
		}
		if (rangeY <= 0) {
			velocityY *= -1;
			rangeY = 0;
		}
		if (rangeY >= 100) {
			velocityY *= -1;
			rangeY = 100;
		}

		if (coolDownTimer.getElapsedTime().asMilliseconds() >= 5000) {
			int dx = position.x - c->getPosition().x;

			if (dx < 0 && direction == 1) {
				state = 1;
				updateSprite();
				coolDownTimer.restart();
			}
			if (dx > 0 && direction == -1) {
				state = 1;
				updateSprite();
				coolDownTimer.restart();
			}
		}

		if (state == 1 && animation.getCurrentFrame() == animation.getFrameCount() - 1) {
			state = 2;
			cout << "Transition Done" << endl;
			updateSprite();
		}
		if (state == 2 && animation.getCurrentFrame() == animation.getFrameCount() - 1) {
			state = 0;
			Position2f start{ position.x + 70, position.y };
			Position2f end{ c->getPosition().x + scroll, c->getPosition().y };
			audioManager->getSound("Audio/Shot.wav").play();
			pm->addProjectile(textureManager, audioManager, start, end);
			updateSprite();
		}

		updateBoundingBox();
		updateAnimation();
	}

	void draw(RenderWindow& window, float scroll = 0) override {
		animation.applyToSprite(sprite);
		sprite.setPosition(position.x - scroll, position.y);

		explodeAnimation.applyToSprite(explosion);
		explosion.setScale(2.f, 2.f);
		explosion.setPosition(position.x + 16 - scroll, position.y + 16);

		if (direction == -1) {
			sprite.setOrigin(width, 0.f);
			sprite.setScale(-2.5f, 2.5f);
		}
		else {
			sprite.setOrigin(0.f, 0.f);
			sprite.setScale(2.5f, 2.5f);
		}

		window.draw(sprite);
		if (drawExplosion) {
			window.draw(explosion);
		}

	}
	void updateBoundingBox() {
		boundingBox.left = position.x + 9;
		boundingBox.top = position.y;
	}

	void updateSprite() {
		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Enemies/BuzzFly.png"));
			animation.setFrameCount(6);
			animation.setCurrentFrame(0);
			animation.setFrameDelay(50);
			animation.setLoop(true);
			break;

		case 1:
			animation.setTexture(textureManager->getTexture("Enemies/BuzzTransition.png"));
			animation.setFrameCount(4);
			animation.setCurrentFrame(0);
			animation.setFrameDelay(200);
			animation.setLoop(false);
			break;

		case 2:
			animation.setTexture(textureManager->getTexture("Enemies/BuzzShoot.png"));
			animation.setFrameCount(4);
			animation.setCurrentFrame(0);
			animation.setFrameDelay(200);
			animation.setLoop(false);
			break;
		}
	}
};

class BatBrain : public FlyingEnemy {
	Clock cooldownTimer;
	int state = 0;

public:
	BatBrain(TextureManager* tex, AudioManager* aud, Position2f pos) : FlyingEnemy(tex, aud) {
		velocityX = 1.f;
		velocityY = 1.f;
		position = pos;
		health = 3;
		direction = 1;

		//Bounding Box
		boundingBox.left = position.x;
		boundingBox.top = position.y;
		boundingBox.width = 96;
		boundingBox.height = 96;

		animation.setTexture(tex->getTexture("Enemies/BatBrainHang.png"));
		animation.setFrameDelay(100);
		animation.setWidth(32);
		animation.setHeight(32);

		width = 32;
	}

	void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) {

		if (killed) return;

		if (position.x - scroll > -96 && position.x - scroll < 1200) {
			if (cooldownTimer.getElapsedTime().asSeconds() >= 3.f) {
				cooldownTimer.restart();

				Position2f target = c->getPosition();
				target.x += scroll;

				lockTarget(target);
				state = 1;
				updateSprite();
			}
			else if (state == 1) {
				position.x += velocityX;
				position.y += velocityY;
			}

			if (position.y >= 600) {
				velocityY *= -1;
			}
			updateBoundingBox();
		}
		updateAnimation();
	}

	void lockTarget(Position2f targetPos) {
		int dx = targetPos.x - position.x;
		int dy = targetPos.y - position.y;
		float dist = sqrt(dx * dx + dy * dy);
		float time = dist / 3.f;
		velocityX = dx / time;
		velocityY = dy / time;

		direction = (velocityX < 0) ? 1 : -1;
	}

	void updateSprite() {
		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Enemies/BatBrainHang.png"));
			animation.setFrameDelay(50);
			animation.setFrameCount(1);
			break;

		case 1:
			animation.setTexture(textureManager->getTexture("Enemies/BatBrainFly.png"));
			animation.setFrameDelay(50);
			animation.setFrameCount(7);
			break;
		}
	}

	void updateBoundingBox() {
		boundingBox.left = position.x;
		boundingBox.top = position.y;
	}
};

class MotoBug : public CrawlingEnemy {
	int range;
	int spawnX;

public:
	MotoBug(TextureManager* tex, AudioManager* aud, Position2f pos) : CrawlingEnemy(tex, aud) {
		animation.setTexture(tex->getTexture("Enemies/MotobugMove.png"));
		animation.setFrameCount(5);
		animation.setFrameDelay(50);
		animation.setWidth(40);
		animation.setHeight(30);

		position = pos;
		spawnX = (int)pos.x;  // Save initial spawn point
		velocityX = 3.f;
		velocityY = 0.f;
		health = 2;
		direction = 1;

		range = 0;  // Start at zero
		boundingBox.left = position.x;
		boundingBox.top = position.y;
		boundingBox.width = 120;
		boundingBox.height = 90;
		width = 40;
	}

	void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) {

		if (killed) return;

		updateAnimation();

		// Calculate the difference in X position between MotoBug and the player
		float dx = c->getPosition().x - (position.x - scroll);

		// Check if MotoBug is within the range of player.x � 5 pixels
		if (dx > -5 && dx < 5) {
			velocityX = 0.f;  // Stop the MotoBug when within the �5 pixel range
		}
		else {
			// Change direction based on the player's X position
			direction = (dx > 0) ? 1 : -1;
			velocityX = 3.f * direction;
		}

		// Predict next position and compute new range
		float nextX = position.x + velocityX;
		int newRange = (int)(nextX - spawnX);

		// Move only if within range [0, 500]
		if (newRange >= 0 && newRange <= 500) {
			position.x = nextX;
			range = newRange;
		}
		else {
			velocityX = 0.f;  // Clamp if out of range
		}

		updateBoundingBox();
	}

	void updateBoundingBox() {
		boundingBox.left = position.x;
		boundingBox.top = position.y;
	}
};

class EggStinger : public Enemy {
	int range;
	Clock cooldownTimer;
	IntRect spikeBox;
	int state;

	int chunkIdx;
	int colIdx;
	int rowIdx;

	Position2f targetPos;

	Clock spikeWaitTimer;
	bool spikeWaitStarted = false;

public:
	EggStinger(TextureManager* tex, AudioManager* aud) : Enemy(tex, aud), range(0), state(0), targetPos{0, 0}, chunkIdx(0), rowIdx(12), colIdx(0) {
		velocityX = 3.f;
		velocityY = 0.f;
		direction = 1;
		position.x = 100;
		position.y = 200;
		targetPos.x = 100;
		targetPos.y = 200;
		health = 20;

		//bounding boxes
		boundingBox.left = position.x + 24;
		boundingBox.top = position.y;
		boundingBox.width = 180;
		boundingBox.height = 159;

		spikeBox.left = position.x + 108;
		spikeBox.top = position.y + 159;
		spikeBox.width = 11;
		spikeBox.height = 20;

		animation.setTexture(tex->getTexture("Enemies/EggStinger.png"));
		animation.setFrameCount(1);
		animation.setFrameDelay(100);
		animation.setWidth(76);
		animation.setHeight(53);

		width = 76;
	}

	void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) {

		if (killed) return;

		if (explodeAnimation.getCurrentFrame() == explodeAnimation.getFrameCount() - 1) {
			drawExplosion = false;
		}

		updateAnimation();

		if (cooldownTimer.getElapsedTime().asSeconds() > 5.f && state == 0) {
			cooldownTimer.restart();

			getBlock(lvl);

			targetPos.x = chunkIdx * 640 + colIdx * 64 - 108 + 27;
			targetPos.y = rowIdx * 64 - 159;

			cout << "Target selected..." << endl;
			state = 1;
		}
		else if (state == 1) {
			int dx = targetPos.x - position.x;
			direction = (dx < 0) ? -1 : 1;
			velocityX = direction * 3.f;

			position.x += velocityX;

			if (dx < 5.f && dx > -5.f) {
				position.x = targetPos.x;
				velocityX = 0.f;
				velocityY = 3.f;
			}

			position.y += velocityY;

			int dy = targetPos.y - position.y;
			if (dy < 5.f && dy > -5.f) {
				position.y = targetPos.y;
				velocityY *= -1;
				state = 2;
			}
		}

		else if (state == 2) {
			if (!spikeWaitStarted) {
				spikeWaitTimer.restart();
				spikeWaitStarted = true;
			}

			// Wait 3 seconds in spike position
			if (spikeWaitTimer.getElapsedTime().asSeconds() > 3.f) {
				velocityY = -3.f;
				state = 3;
				spikeWaitStarted = false;
				lvl->getChunks()[chunkIdx]->getBlocks()[rowIdx][colIdx].setType(0);
				explosion.setPosition(chunkIdx * 640 + colIdx * 64 - 16 - scroll, rowIdx * 64 - 16);
				drawExplosion = true;
				explodeAnimation.setCurrentFrame(0);
			}
		}
		else if (state == 3) {
			position.y += velocityY;

			if (position.y <= 200) {
				position.y = 200;
				velocityY = 0.f;
				state = 0;
				velocityX = 3.f;
				cooldownTimer.restart();
			}
		}

		else if (state == 0) {

			position.x += velocityX;

			if (position.x >= 650) {
				position.x = 650;
				velocityX = -3.f;
				direction = -1;
			}
			else if (position.x <= 100) {
				position.x = 100;
				velocityX = 3.f;
				direction = 1;
			}
		}

		updateBoundingBox();
		updateSprite();
	}

	void getBlock(Level* lvl) {
		srand(time(0));
		while (1) {
			chunkIdx = rand() % 2;
			colIdx = rand() % 10;

			if (((colIdx == 0 || colIdx == 1) && chunkIdx == 0) || ((colIdx == 6 || colIdx == 7 || colIdx == 8 || colIdx == 9) && chunkIdx == 1)) {
				continue;
			}

			if (lvl->getChunks()[chunkIdx]->getBlocks()[rowIdx][colIdx].getType() == 0) {
				continue;
			}
			else {
				break;
			}
		}
	}

	void updateBoundingBox() {
		boundingBox.left = position.x + 24;
		boundingBox.top = position.y;

		spikeBox.top = position.y + 159;

		if (direction == 1) {
			spikeBox.left = position.x + 108;
		}
		else {
			spikeBox.left = position.x + 228 - 108 - 11;
		}
	}

	void updateSprite() {
		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Enemies/EggStinger.png"));
			animation.setFrameCount(1);
			animation.setFrameDelay(100);
			animation.setHeight(53);
			animation.setLoop(true);
			break;

		case 1:
			animation.setTexture(textureManager->getTexture("Enemies/EggStingerTransition.png"));
			animation.setFrameCount(4);
			animation.setFrameDelay(100);
			animation.setHeight(73);
			animation.setLoop(true);
			break;

		case 2:
			animation.setTexture(textureManager->getTexture("Enemies/EggStingerSpike.png"));
			animation.setFrameCount(1);
			animation.setFrameDelay(100);
			animation.setHeight(73);
			animation.setLoop(true);
			break;
		}
	}

	void handleSpikeCollision(CharacterManager* cm, ProjectileManager* pm, float scroll, Level* lvl) {
		Character* c = cm->getCurrentCharacter();
		float newX = spikeBox.left - scroll;

		IntRect temp = { static_cast<int>(newX), spikeBox.top, spikeBox.width, spikeBox.height };

		bool collisionDetected = isColliding(c->getBoundingBox(), temp);

		if (collisionDetected) {
			cm->takeDamage();
		}
	}
};