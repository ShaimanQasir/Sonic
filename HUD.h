#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "levelManager.h"
#include "CharacterManager.h"

using namespace std;
using namespace sf;

class HUD {
	Clock elapsedTime;
	int score;
	int hp;

	Font font;
	Text timeText, ringText, scoreText, levelText;

	Sprite characterIcons[3];
	Sprite heart;
	Sprite ring;

	IntRect bg;

	Sprite bg1;
	Sprite bg2;

public:
	HUD(TextureManager* tex);
	~HUD() {}

	int getScore() const;

	void setScore(int score);
	void update(CharacterManager* cm, int levelNum);
	void setLevel(int level);
	void draw(RenderWindow& window, int levelNum);
};

HUD::HUD(TextureManager* tex) : score(0), hp(3) {
	if (!font.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
		cout << "Error loading font" << endl;
	}

	bg1.setTexture(tex->getTexture("Utilities/HudBG.png"));
	bg1.setPosition(0, 0);

	bg2.setTexture(tex->getTexture("Utilities/HudBG2.png"));
	bg2.setPosition(0, 800);

	// Time
	timeText.setFont(font);
	timeText.setCharacterSize(24);
	timeText.setFillColor(Color::Yellow);
	timeText.setPosition(20, 20);

	// Rings
	ringText.setFont(font);
	ringText.setCharacterSize(24);
	ringText.setFillColor(Color::Yellow);
	ringText.setPosition(60, 60);

	// Score
	scoreText.setFont(font);
	scoreText.setCharacterSize(24);
	scoreText.setFillColor(Color::Yellow);
	scoreText.setPosition(20, 100);

	// Level
	levelText.setFont(font);
	levelText.setCharacterSize(24);
	levelText.setFillColor(Color::Yellow);
	levelText.setPosition(20, 140);

	// Heart icon
	heart.setTexture(tex->getTexture("Tiles/Heart.png"));
	heart.setTextureRect(IntRect(0, 0, 64, 64));
	heart.setScale(0.4f, 0.4f);
	heart.setPosition(20, 180);

	// Ring icon
	ring.setTexture(tex->getTexture("Tiles/Ring.png"));
	ring.setTextureRect(IntRect(0, 0, 64, 64));
	ring.setScale(0.6f, 0.6f);
	ring.setPosition(20, 60);

	// Character icons at bottom left
	characterIcons[0].setTexture(tex->getTexture("Characters/Sonic/Idle.png"));
	characterIcons[1].setTexture(tex->getTexture("Characters/Knuckles/Idle.png"));
	characterIcons[2].setTexture(tex->getTexture("Characters/Tails/Idle.png"));
	for (int i = 0; i < 3; i++) {
		characterIcons[i].setScale(3.f, 3.f);
		characterIcons[i].setTextureRect(IntRect(0, 0, 40, 20));
		characterIcons[i].setPosition(i * 80, 820);
	}
	characterIcons[2].setTextureRect(IntRect(0, 5, 40, 20));

}

// Getter for score
int HUD::getScore() const {
	return score;
}

// Setter for score
void HUD::setScore(int newScore) {
	score = newScore;
	scoreText.setString("Score: " + to_string(score));
}

void HUD::setLevel(int level) {
	levelText.setString("Level: " + to_string(level));
}

// Draw function
void HUD::draw(RenderWindow& window, int levelNum) {

	window.draw(bg1);
	window.draw(bg2);

	window.draw(timeText);
	window.draw(ring);
	window.draw(ringText);
	window.draw(scoreText);
	window.draw(levelText);

	for (int i = 0; i < hp; i++) {
		heart.setPosition(i * 38.4 + 20, 180);
		window.draw(heart);
	}

	for (int i = 0; i < 3; ++i)
		window.draw(characterIcons[i]);
}

// Update function
void HUD::update(CharacterManager* cm, int levelNum) {
	// Time
	Time elapsed = elapsedTime.getElapsedTime();
	int sec = (int)elapsed.asSeconds();
	int min = 0;
	while (sec >= 60) {
		min++;
		sec -= 60;
	}
	timeText.setString("Time: " + to_string(min) + " : " + to_string(sec));

	// Get rings from CharacterManager
	int ringsCollected = cm->getRings(); // Assuming you have a getRings() method in CharacterManager

	// Update rings display
	ringText.setString(" x " + to_string(ringsCollected));

	// Score
	score = ringsCollected * levelNum * 100 + cm->getKills() * levelNum * 500;
	scoreText.setString("Score: " + to_string(score));

	// Level
	levelText.setString("Level: " + to_string(levelNum));

	hp = cm->getHealthPoints();

	// Active Character Indicator
	int activeIndex = cm->getCurrentCharacterIdx(); // Assuming this function exists
	for (int i = 0; i < 3; ++i) {
		if (i == activeIndex)
			characterIcons[i].setColor(Color::White); // Highlighted
		else
			characterIcons[i].setColor(Color(128, 128, 128)); // Dimmed
	}
}