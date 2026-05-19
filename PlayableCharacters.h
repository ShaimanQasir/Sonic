#pragma once
#include "Character.h"


class Sonic : virtual public Character {
public:

	Sonic(TextureManager* tex, AudioManager* aud) : Character(tex, aud) {

		animation.setTexture(tex->getTexture("Characters/Sonic/Idle.png"));
		animation.setFrameDelay(100);

		position.x = 250;
		position.y = 600;

		velocityX = 0;
		maxVelocity = 8.f;

	}
	~Sonic() override {}

	void updateSprite() override {
		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Characters/Sonic/Idle.png"));
			animation.setFrameCount(1);

			resetBounds();
			break;
		case 1:
			animation.setTexture(textureManager->getTexture("Characters/Sonic/Run.png"));
			animation.setFrameCount(12);

			resetBounds();
			break;
		case 2:
			animation.setTexture(textureManager->getTexture("Characters/Sonic/Sprint.png"));
			animation.setFrameCount(8);

			resetBounds();
			break;
		case 3:
			animation.setTexture(textureManager->getTexture("Characters/Sonic/Jump.png"));
			animation.setFrameCount(8);
			break;
		}
		
		animation.setCurrentFrame(0);
		animation.setFrameDelay(50);

	}

};

class Knuckles : virtual public Character {

public:
	Knuckles(TextureManager* tex, AudioManager* aud) : Character(tex, aud) {
		animation.setTexture(tex->getTexture("Characters/Knuckles/Idle.png"));
		animation.setFrameDelay(100);
		position.x = 150;
		position.y = 600;

		boundingBox.left = position.x + 18;
		boundingBox.top = position.y + 12;
		boundingBox.width = 84;
		boundingBox.height = 108;

		velocityX = 0;
		maxVelocity = 6.f;
	}
	~Knuckles() override {}

	void updateSprite() override {

		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Characters/Knuckles/Idle.png"));
			animation.setFrameCount(1);

			resetBounds();
			break;
		case 1:
			animation.setTexture(textureManager->getTexture("Characters/Knuckles/Run.png"));
			animation.setFrameCount(7);

			resetBounds();
			break;
		case 2:
			animation.setTexture(textureManager->getTexture("Characters/Knuckles/Sprint.png"));
			animation.setFrameCount(5);

			resetBounds();
			break;
		case 3:
			animation.setTexture(textureManager->getTexture("Characters/Knuckles/Jump.png"));
			animation.setFrameCount(8);

			setBoundsForRoll();
			break;
		case 4:
			animation.setTexture(textureManager->getTexture("Characters/Knuckles/Punch.png"));
			animation.setFrameCount(5);

			resetBounds();
			break;
		}

		animation.setCurrentFrame(0);
		animation.setFrameDelay(50);

	}
};

class Tails : virtual public Character {
	Clock abilityTimer;
protected:
	int maxTimer;

public:
	Tails(TextureManager* tex, AudioManager* aud) : Character(tex, aud) {
		animation.setTexture(tex->getTexture("Characters/Tails/Idle.png"));
		animation.setFrameDelay(50);
		position.x = 100;
		position.y = 600;

		boundingBox.left = position.x + 18;
		boundingBox.top = position.y + 12;
		boundingBox.width = 84;
		boundingBox.height = 108;

		velocityX = 0;
		maxVelocity = 6.f;
		maxTimer = 7000;
	}
	~Tails() override {}

	void saveData(ofstream& out) override {
		Character::saveData(out);
		out << maxTimer << " ";
	}

	void loadData(std::ifstream& in) override {
		Character::loadData(in);  // Load base class data
		in >> maxTimer;           // Load derived class data
	}

	void updateSprite() override {

		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Characters/Tails/Idle.png"));
			animation.setFrameCount(1);
			
			animation.setWidth(40);
			animation.setHeight(40);
			resetBounds();
			break;
		case 1:
			animation.setTexture(textureManager->getTexture("Characters/Tails/Run.png"));
			animation.setFrameCount(8);

			animation.setWidth(50);
			animation.setHeight(40);
			resetBounds();
			break;
		case 2:
			animation.setTexture(textureManager->getTexture("Characters/Tails/Sprint.png"));
			animation.setFrameCount(5);


			animation.setWidth(40);
			animation.setHeight(40);
			resetBounds();
			break;
		case 3:
			animation.setTexture(textureManager->getTexture("Characters/Tails/Jump.png"));
			animation.setFrameCount(3);

			animation.setWidth(40);
			animation.setHeight(40);
			setBoundsForRoll();
			break;
		case 5:
			animation.setTexture(textureManager->getTexture("Characters/Tails/Flying.png"));
			animation.setFrameCount(2);
			animation.setWidth(40);
			animation.setHeight(40);
			resetBounds();
			break;

		}

		animation.setCurrentFrame(0);
		animation.setFrameDelay(50);

	}

	void setAbilityTimer(int t) {
		maxTimer = t;
	}

	void handleJump() override {

		wKeyCurrentlyPressed = Keyboard::isKeyPressed(Keyboard::W);

		Character::handleJump();  //Keep base jump

		if (!wKeyCurrentlyPressed && wKeyPreviouslyPressed && state == 3 && !onGround) {
			canFly = true;
		}

		//Add flying trigger
		if (canFly && wKeyCurrentlyPressed && !wKeyPreviouslyPressed && state == 3 && !onGround) {
			state = 5; // start flying
			canFly = false;
		}

		wKeyPreviouslyPressed = wKeyCurrentlyPressed;
	}

	void applyGravity() override {
		if (state == 5) { 
			if (wKeyCurrentlyPressed && abilityTimer.getElapsedTime().asMilliseconds() < maxTimer) {
				velocityY = -5.f;

				if ((abilityTimer.getElapsedTime().asMilliseconds() / 30) % 2 == 0) {
					audioManager->getSound("Audio/Flying.wav").play();
				}
			}
			else if (abilityTimer.getElapsedTime().asMilliseconds() >= maxTimer) {
				state = 3;
				velocityY = 3.f; 
			}
			else {
				velocityY = 3.f;
			}
		}
		else {
			Character::applyGravity();
		}
	}
	void handleCollision(Level* lvl, float scroll, int* collisionType, BlockIndex index) override {
		Character::handleCollision(lvl, scroll, collisionType, index);

		if (onGround) {
			abilityTimer.restart();  //reset flight time
			canFly = false;
		}
		
	}
};

class Shadow : virtual public Knuckles, virtual public Tails {
public:
	Shadow(TextureManager* tex, AudioManager* aud)
		: Character(tex, aud), Knuckles(tex, aud), Tails(tex, aud) {

		animation.setTexture(tex->getTexture("Characters/Shadow/Idle.png"));
		animation.setFrameCount(1);

		position.x = 250;
		position.y = 600;

		velocityX = 0;
		maxVelocity = 10.f;

		maxTimer = 15000;
	}

	~Shadow() override {}

	void updateSprite() override {
		switch (state) {
		case 0:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Idle.png"));
			animation.setFrameCount(1);
			animation.setWidth(40);
			animation.setHeight(40);
			resetBounds();
			break;
		case 1:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Run.png"));
			animation.setFrameCount(8);
			resetBounds();
			break;
		case 2:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Run.png"));
			animation.setFrameCount(8);
			animation.setFrameDelay(25);
			resetBounds();
			break;
		case 3:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Jump.png"));
			animation.setFrameCount(4);
			setBoundsForRoll();
			break;
		case 4:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Punch.png"));
			animation.setFrameCount(8);
			resetBounds();
			break;
		case 5:
			animation.setTexture(textureManager->getTexture("Characters/Shadow/Flying.png"));
			animation.setFrameCount(2);
			resetBounds();
			break;
		}

		animation.setCurrentFrame(0);
		animation.setFrameDelay(50);
	}

	void handleInput() override {
		Tails::handleInput();
	}

	void handleJump() override {
		Tails::handleJump();
	}

	void applyGravity() override {
		Tails::applyGravity();
	}

	void handleCollision(Level* lvl, float scroll, int* collisionType, BlockIndex index) override {
		Tails::handleCollision(lvl, scroll, collisionType, index);
	}
};