#pragma once
#include "Entity.h"
#include "collisionDetection.h"
#include "AudioManager.h"

class Character : public Entity {
protected:

	float acceleration;
	float gravity;
	float velocityX;
	float velocityY;
	float maxVelocity;
	int state;	   //0 -> idle, 1 -> move, 2 -> sprint, 3 -> jumping, 4 -> punch, 5 -> flying
	int direction; //For Sprite direction
	IntRect boundingBox;
	bool onGround;
	int rings;
	bool isJumping;
	bool wKeyPreviouslyPressed = false;
	bool wKeyCurrentlyPressed = false;
	bool canFly = false;
	float lastScroll = 0.f;
	float factor;
	bool visible = true;

public:

	Character(TextureManager* tex, AudioManager* aud) : Entity(tex, aud), acceleration(0.2f), gravity(0.4f),
		velocityY(0.0f), state(0), direction(1), maxVelocity(15.f), rings(0) {
		boundingBox.left = position.x + 18;
		boundingBox.top = position.y + 12;
		boundingBox.width = 84;
		boundingBox.height = 108;
		onGround = false;
		isJumping = false;
		factor = 1.5f;
	}
	virtual ~Character() {};

	virtual void saveData(ofstream& out) {
		out << position.x << " "
			<< position.y - 10 << " "
			<< acceleration << " "
			<< gravity << " "
			<< velocityX << " "
			<< velocityY << " "
			<< maxVelocity << " "
			<< state << " "
			<< direction << " "
			<< ((onGround) ? '1' : '0') << " "
			<< rings << " "
			<< ((isJumping) ? '1' : '0') << " "
			<< ((wKeyPreviouslyPressed) ? '1' : '0') << " "
			<< ((wKeyCurrentlyPressed) ? '1' : '0') << " "
			<< ((canFly) ? '1' : '0') << " "
			<< lastScroll << " "
			<< factor << " "
			<< ((visible) ? '1' : '0') << " ";
	}

	virtual void loadData(std::ifstream& in) {
		int onGroundInt, isJumpingInt, wKeyPrevInt, wKeyCurrInt, canFlyInt, visibleInt;

		in >> position.x 
			>> position.y
			>> acceleration
			>> gravity
			>> velocityX
			>> velocityY
			>> maxVelocity
			>> state
			>> direction
			>> onGroundInt
			>> rings
			>> isJumpingInt
			>> wKeyPrevInt
			>> wKeyCurrInt
			>> canFlyInt
			>> lastScroll
			>> factor
			>> visibleInt;

		onGround = (onGroundInt != 0);
		isJumping = (isJumpingInt != 0);
		wKeyPreviouslyPressed = (wKeyPrevInt != 0);
		wKeyCurrentlyPressed = (wKeyCurrInt != 0);
		canFly = (canFlyInt != 0);
		visible = (visibleInt != 0);
		updateSprite();
		updateAnimation();
	}


	int getState() const {
		return state;
	}

	bool isOnGround() const {
		return onGround;
	}

	int getDirection() const {
		return direction;
	}

	void setFactor(float f) {
		factor = f;
	}

	void setVisible(bool isVisible) {
		visible = isVisible;
	}

	void setGravity(float g) {
		gravity = g;
	}
	void setVelX(float v) {
		velocityX = v;
	}
	void setVelY(float v) {
		velocityY = v;
	}
	//Drawing Sprite
	void draw(RenderWindow& window, float scroll = 0) {
		if (!visible) return;
		animation.applyToSprite(sprite);
		sprite.setPosition(position.x, position.y);

		//Handle sprite flipping
		if (direction == -1 && state != 3) {
			sprite.setOrigin(40.f, 0.f);
			sprite.setScale(-3.f, 3.f);
		}
		else {
			sprite.setOrigin(0.f, 0.f);
			sprite.setScale(3.f, 3.f);
		}

		//Draw character sprite
		window.draw(sprite);
	}

	float getVelX() const {
		return velocityX;
	}

	float getVelY() const {
		return velocityY;
	}

	virtual void setAbilityTimer(int t) {}

	IntRect getBoundingBox() const {
		return boundingBox;
	}

	virtual void move(float& scroll, Level* lvl) {
		BlockIndex index = getBlockIndexFromPosition(Position2f{ position.x + (scroll * 2) + velocityX, position.y + velocityY });
		int* collisionType = checkTileCollision(boundingBox, index, lvl, scroll, velocityX, velocityY);

		handleInput();
		handleJump();
		applyGravity();
		handleCollision(lvl, scroll, collisionType, index);
		handleState();
		applyMovement(scroll, lvl);

		delete[] collisionType;
	}

	void follow(Level* lvl, const Character* target, const LeaderFrameSnapshot& targetFrame, float scroll, bool isTails, bool isKnuckles) {
		float scrollDelta = scroll - lastScroll;

		if (targetFrame.state == 5 && isTails && ((position.x - (targetFrame.x - scroll)) * (position.x - (targetFrame.x - scroll))) < 16384) {
			// Snap into hanging position if close enough
			position.x = targetFrame.x - scroll;
			position.y = targetFrame.y + (isKnuckles ? 200 : 100);
			onGround = targetFrame.onGround;
			direction = targetFrame.direction;
			state = 0;
		}
		else if (targetFrame.state == 5 && isTails) {
			// Passive state: scroll with the level, but don't follow target position
			position.x -= scrollDelta; // Move opposite to scroll delta
			state = 0;
		}
		else {
			// Normal follow behavior
			position.x = targetFrame.x - scroll;
			position.y = targetFrame.y;
			state = targetFrame.state;
			onGround = targetFrame.onGround;
			direction = targetFrame.direction;
		}

		lastScroll = scroll; // Update for next frame
	}



	void update(float& scroll, Level* lvl, bool isTails) {
		
		int prevState = state;
		animation.update();
		move(scroll, lvl);

		//Update sprite only if state changed
		if (state != prevState) {
			updateSprite();
		}

		updateBoundingBox();
	}

	void updateFollower(Level* lvl, const Character* target, const LeaderFrameSnapshot& targetFrame, float scroll, bool isTails, bool isKnuckles) {

		int prevState = state;
		animation.update();
		follow(lvl,target, targetFrame, scroll, isTails, isKnuckles);

		if (state != prevState) {
			updateSprite();
		}

		updateBoundingBox();
	}
	

	void updateBoundingBox() {

		boundingBox.left = position.x + 18;
		if (state == 3) {
			boundingBox.top = position.y + 36;
		}
		else {
			boundingBox.top = position.y + 12;
		}
	}

	void resetBounds() {
		boundingBox.left = position.x + 18;
		boundingBox.top = position.y + 12;
		boundingBox.width = 84;
		boundingBox.height = 108;
	}

	void setBoundsForRoll() {
		boundingBox.left = position.x + 13;
		boundingBox.top = position.y + 36;
		boundingBox.width = 84;
		boundingBox.height = 84;
	}

	void setMaxVelX(float v) {
		maxVelocity = v;
	}

	void setState(int s) {
		state = s;
	}
	virtual void updateSprite() = 0;
protected:
	virtual void handleInput() {
		if (Keyboard::isKeyPressed(Keyboard::D)) {
			if (velocityX < 0) {
				velocityX += acceleration * 2.f;
			}
			else {
				velocityX += acceleration;
				if (velocityX > maxVelocity) {
					velocityX = maxVelocity;
				}
			}
		}
		//Moving Left
		else if (Keyboard::isKeyPressed(Keyboard::A)) {
			if (velocityX > 0) {
				velocityX -= acceleration * 2.f;
			}
			else {
				velocityX -= acceleration;
				if (velocityX < -maxVelocity) {
					velocityX = -maxVelocity;
				}
			}
		}
		//Deceleration
		else {
			if (velocityX > 0) {
				velocityX -= acceleration * factor;
				if (velocityX <= 0.1f && state != 3 && state != 4 && state != 5) {
					velocityX = 0;
					state = 0;
				}
			}

			else if (velocityX < 0) {
				velocityX += acceleration * factor;
				if (velocityX >= -0.1f && state != 3 && state != 4 && state != 5) {
					velocityX = 0;
					state = 0;
				}
			}
			else {
				velocityX = 0;
				if (state != 3 && state != 4 && state != 5) state = 0;
			}
		}
	}

	virtual void handleJump() {
		wKeyCurrentlyPressed = Keyboard::isKeyPressed(Keyboard::W);
		if (wKeyCurrentlyPressed && !wKeyPreviouslyPressed) {
			if (!isJumping && onGround) {
				audioManager->getSound("Audio/Jump.wav").play();
				velocityY = -20.f;
				onGround = false;
				state = 3;
				isJumping = true;
				setBoundsForRoll();
			}
		}
	}

	virtual void applyGravity() {
		if (!onGround) {
			velocityY += gravity * 2.f;
			if (velocityY > maxVelocity * 2) velocityY = maxVelocity * 2;
		}
	}

	virtual void handleCollision(Level* lvl, float scroll, int* collisionType, BlockIndex index) {

		int chunkIdx = index.chunkIndex;
		int blockX = index.blockX;
		int blockY = index.blockY;

		int blockType = lvl->getChunks()[chunkIdx]->getBlocks()[blockY + 1][blockX].getType();
		if (onGround && blockType != 1) {
			velocityY += gravity;
			if (velocityY > maxVelocity * 2) velocityY = maxVelocity * 2;
		}

		// Horizontal
		if (collisionType[0] && velocityX > 0) velocityX = 0;
		if (collisionType[1] && velocityX < 0) velocityX = 0;

		// Landing
		if (collisionType[2] && velocityY > 0) {
			velocityY = 0;
			onGround = true;
			state = 0;
			isJumping = false;
		}

		// Top hit
		if (collisionType[3] && velocityY < 0) velocityY = 0;

		// Adjust Y alignment on ground slopes/platforms
		blockType = lvl->getChunks()[chunkIdx]->getBlocks()[blockY + 2][blockX + 1].getType();
		if (onGround && ((int)position.y) % 64 != 0 && blockType == 6 && position.y + 120 - (blockY + 2) * 64 > 3) {
			position.y = ((int)(position.y + 120) / 64) * 64 - 120;
		}
	}

	virtual void handleState() {
		if ((velocityX == maxVelocity || velocityX == -maxVelocity) && state != 3 && state != 4 && state != 5) state = 2;
		else if (velocityX && state != 3 && state != 4 && state != 5) state = 1;

		if (velocityX > 0.2f) direction = 1;
		else if (velocityX < -0.2f) direction = -1;
	}

	virtual void applyMovement(float& scroll, Level* lvl) {
		position.y += velocityY;
		scroll += velocityX;

		if (scroll < 0) {
			scroll = 0;
			position.x += velocityX;
		}
		else if (scroll > (640 * lvl->getSize() - 1200) / 2) {
			scroll = (640 * lvl->getSize() - 1200) / 2;
			position.x += velocityX;
		}
	}
};
