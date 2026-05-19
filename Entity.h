#pragma once
#include <SFML/Graphics.hpp>
#include "animation.h"   
#include "utilities.h"   
#include "textureManager.h"
#include "levelManager.h"
#include <fstream>
using namespace sf;

class Entity {
protected:
    Position2f position;
    Sprite sprite;
    Animation animation;
    bool status;
    TextureManager* textureManager;
    AudioManager* audioManager;

public:

    Entity(TextureManager* tex, AudioManager* aud) : animation(), status(true), textureManager(tex), audioManager(aud) {}
    virtual ~Entity() {}; //Abstract Destructor 

    Position2f getPosition() const {
        return position;
    }

    void setPosition(const Position2f& pos) {
        position = pos;
        sprite.setPosition(static_cast<float>(pos.x), static_cast<float>(pos.y));
    }

    void updateAnimation() {
        animation.update();
    }
    bool getStatus() const {
        return status;
    }
    void deactivate() {
        status = false;
    }
    void setSprite(const Texture& texture) {
        sprite.setTexture(texture);
    }

    void setAnimation(const Animation& anim) {
        animation = anim;
    }

    Animation* getAnimation() {
        return &animation;
    }

};
