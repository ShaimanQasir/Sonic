#pragma once
#include "iostream"
#include <SFML/Graphics.hpp>
#include "textureManager.h"
#include <fstream>
using namespace std;
using namespace sf;

class LeaderBoard {
	string names[10];
	int scores[10];
	int maxEntries;
	Font font;
	Text nameTexts[10];
	Text scoreTexts[10];
	Text header;
	Sprite sprite;

public:
	LeaderBoard(TextureManager* tex) {
		maxEntries = 10;
		if (!font.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
			cout << "Error loading font" << endl;
		}

		sprite.setTexture(tex->getTexture("Utilities/LeaderBoardBG.png"));
		sprite.setPosition(0, 0);

		ifstream input("Data/HighScores.txt");

		if (!input.is_open()) {
			cout << "Error opening file" << endl;
			exit(0);
		}

		for (int i = 0; i < maxEntries; i++) {
			input >> names[i] >> scores[i];

			nameTexts[i].setFont(font);
			nameTexts[i].setString(names[i]);
			nameTexts[i].setCharacterSize(40);
			nameTexts[i].setFillColor(Color::White);
			nameTexts[i].setPosition(100, 200 + i * 60);

			scoreTexts[i].setFont(font);
			scoreTexts[i].setString(to_string(scores[i]));
			scoreTexts[i].setCharacterSize(40);
			scoreTexts[i].setFillColor(Color::White);
			scoreTexts[i].setPosition(800, 200 + i * 60);
		}

		header.setFont(font);
		header.setString("LEADERBOARD");
		header.setCharacterSize(80);
		header.setFillColor(Color::Yellow);
		header.setPosition(100, 50);
	}

	void add(const string& name, int score) {
		// Find the position where the score should be inserted
		int pos = -1;
		for (int i = 0; i < maxEntries; i++) {
			if (score > scores[i]) {
				pos = i;
				break;
			}
		}

		// If score is too low, don't add
		if (pos == -1) return;

		// Shift down the lower scores to make space
		for (int i = maxEntries - 1; i > pos; i--) {
			scores[i] = scores[i - 1];
			names[i] = names[i - 1];
		}

		// Insert the new score and name
		scores[pos] = score;
		names[pos] = name;

		// Update text objects
		for (int i = 0; i < maxEntries; i++) {
			nameTexts[i].setString(names[i]);
			scoreTexts[i].setString(to_string(scores[i]));
		}
	}


	void draw(RenderWindow& window) {
		window.draw(sprite);
		window.draw(header);
		for (int i = 0; i < maxEntries; i++) {
			window.draw(nameTexts[i]);
			window.draw(scoreTexts[i]);
		}
	}

	void saveToFile() {
		ofstream output("Data/HighScores.txt");
		if (!output.is_open()) {
			cout << "Error opening file for writing" << endl;
			return;
		}
		for (int i = 0; i < maxEntries; i++) {
			output << names[i] << " " << scores[i] << endl;
		}
	}
};