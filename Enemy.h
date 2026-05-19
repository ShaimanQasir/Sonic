#pragma once
#include "Entity.h"
#include "collisionDetection.h"
#include "ProjectileManager.h"

class Enemy : public Entity {
protected:

    float velocityX, velocityY;
    int health;
    int direction; 
	float width;
    IntRect boundingBox;
	Clock invincibilityTimer;
	Sprite explosion;
	Animation explodeAnimation;
	bool drawExplosion;
	Clock killTimer;
	bool killed;

public:
    Enemy(TextureManager* tex, AudioManager* aud)
        : Entity(tex, aud), velocityX(0), velocityY(0), health(1), direction(1) {
		explodeAnimation.setTexture(tex->getTexture("Utilities/Explosion.png"));
		explodeAnimation.setFrameCount(4);
		explodeAnimation.setFrameDelay(150);
		explodeAnimation.setLoop(false);
		explodeAnimation.setHeight(32);
		explodeAnimation.setWidth(32);
		drawExplosion = false;
		killed = false;
	}

    virtual ~Enemy() {}

	void takeDamage() {
		if (invincibilityTimer.getElapsedTime().asSeconds() > 1) {
			if (width == 76) {
				health--;
			}
			else {
				health = 0;
			}
			invincibilityTimer.restart();
		}
	}

	virtual void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) = 0;

	virtual void handleSpikeCollision(CharacterManager* cm, ProjectileManager* pm, float scroll, Level* lvl) {}

    virtual void draw(RenderWindow& window, float scroll = 0) {
        animation.applyToSprite(sprite);
        sprite.setPosition(position.x - scroll, position.y);

		explodeAnimation.applyToSprite(explosion);
		explosion.setScale(3.f, 3.f);
		//explosion.setPosition(position.x + 16 - scroll, position.y + 16);

		if (direction == -1) {
			sprite.setOrigin(width, 0.f);
			sprite.setScale(-3.f, 3.f);
		}
		else {
			sprite.setOrigin(0.f, 0.f);
			sprite.setScale(3.f, 3.f);
		}

        window.draw(sprite);
		if (drawExplosion) {
			window.draw(explosion);
		}

    }

	void damageManagement(CharacterManager* cm, float scroll) {

		if (drawExplosion) {
			explodeAnimation.update();

			if (explodeAnimation.getCurrentFrame() == explodeAnimation.getFrameCount()) {
				drawExplosion = false;
			}
		}

		if (killed && killTimer.getElapsedTime().asSeconds() >= 0.5f) {
			status = false;
		}

		if (killed) return;

		Character* c = cm->getCurrentCharacter();
		float newX = boundingBox.left - scroll;

		IntRect temp = { static_cast<int>(newX), boundingBox.top, boundingBox.width, boundingBox.height };

		bool collisionDetected = isColliding(c->getBoundingBox(), temp);

		if (collisionDetected) {
			if (c->getState() == 3) {
				takeDamage();
				if (health <= 0) {
					killTimer.restart();
					killed = true;
					audioManager->getSound("Audio/EnemyHit.mp3").play();
					cm->incKills();

					drawExplosion = true;
					explodeAnimation.setCurrentFrame(0);
					explosion.setPosition(position.x - 16 - scroll, position.y - 16);
				}
			}
			else {
				cm->takeDamage();
			}
		}
	}

	int getWidth() {
		return width;
	}

	virtual void updateBoundingBox() = 0;

};

/*---------Further Catagorization-----------*/
class CrawlingEnemy : public Enemy {

public:
	CrawlingEnemy(TextureManager* tex, AudioManager* aud) : Enemy(tex, aud) {}
	virtual void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) = 0;
	virtual void updateBoundingBox() = 0;

};
class FlyingEnemy : public Enemy {
public:
	FlyingEnemy(TextureManager* tex, AudioManager* aud) : Enemy(tex, aud) {}
	virtual void update(Character* c, ProjectileManager* pm, float scroll, Level* lvl) = 0;
	virtual void updateBoundingBox() = 0;
};
/*------------------------------------------*/