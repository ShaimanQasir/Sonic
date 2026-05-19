#pragma once
#include "Entity.h"
#include <cmath>

class Projectile : public Entity {
	float velocityX;
	float velocityY;
	Position2f targetPos;
	IntRect boundingBox;

public:

	Projectile(TextureManager* tex, AudioManager* aud, Position2f i_pos, Position2f t_pos) : Entity(tex, aud), targetPos(t_pos) {
		position = i_pos;

		//cout << i_pos.x << ", " << t_pos.x << endl;

		boundingBox.left = position.x;
		boundingBox.top = position.y;
		boundingBox.width = 32;
		boundingBox.height = 29;

		int dx = targetPos.x - position.x;
		int dy = targetPos.y - position.y;
		float dist = sqrt(dx * dx + dy * dy);
		float time = dist / 10.f;
		velocityX = dx / time;
		velocityY = dy / time;

		animation.setTexture(tex->getTexture("Utilities/FireBall.png"));
		animation.setFrameCount(1);
	}

	void update(float scroll) {
		position.x += velocityX;
		position.y += velocityY;

		if (position.y > 900 || position.y < -100 || position.x - scroll < 0) {
			deactivate();
		}

		updateBoundingBox();
	}

	void updateBoundingBox() {
		boundingBox.left = position.x;
		boundingBox.top = position.y;
	}

	void draw(RenderWindow& window, float scroll) {
		animation.applyToSprite(sprite);
		sprite.setPosition(position.x - scroll, position.y);
		window.draw(sprite);
		//cout << position.x << ", " << position.y << endl;
	}

	IntRect getBoundingBox() const {
		return boundingBox;
	}
};