#pragma once
#include "globalDependencies.h"
#include "textureManager.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
using namespace std;
using namespace sf;


class IntroManager {
    Font font;
    Text text1, text2, text22;
    Text namePrompt;
    Text inputText;

    Clock clock;
    float alpha = 0;
    float fadeSpeed = 100.f;

    int stage = 0; // 0: fadeIn text1, 1: fadeOut text1, 2: fadeIn text2, 3: fadeOut text2

    bool fadingIn = true;
    bool waitingForName = false;
    bool nameEntered = false;

    string playerName;

public:
    IntroManager() {
        if (!font.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
            cout << "Failed to load font!" << endl;
        }

        text1.setFont(font);
        text1.setString("A product of SAGGA's Production");
        text1.setCharacterSize(40);
        text1.setFillColor(Color(255, 255, 255, 0));
        text1.setPosition(200, 400);

        text2.setFont(font);
        text2.setString("Created by Unknown");
        text2.setCharacterSize(40);
        text2.setFillColor(Color(255, 255, 255, 0));
        text2.setPosition(330, 400);

        text22.setFont(font);
        text22.setString("For their Fun Project");
        text22.setCharacterSize(40);
        text22.setFillColor(Color(255, 255, 255, 0));
        text22.setPosition(330, 450);

        namePrompt.setFont(font);
        namePrompt.setString("Enter Your Name:");
        namePrompt.setCharacterSize(60);
        namePrompt.setFillColor(Color::White);
        namePrompt.setPosition(270, 350);

        inputText.setFont(font);
        inputText.setCharacterSize(60);
        inputText.setFillColor(Color::Yellow);
        inputText.setPosition(270, 420);
    }

    void update() {
        float delta = clock.restart().asSeconds();

        if (stage >= 4) {
            waitingForName = true;
            return;
        }

        if (fadingIn) {
            alpha += fadeSpeed * delta;
            if (alpha >= 255) {
                alpha = 255;
                fadingIn = false;
                stage++;
            }
        }
        else {
            alpha -= fadeSpeed * delta;
            if (alpha <= 0) {
                alpha = 0;
                fadingIn = true;
                stage++;
            }
        }

        unsigned char alphaByte = static_cast<unsigned char>(alpha);

        if (stage == 0 || stage == 1) {
            text1.setFillColor(Color(255, 255, 255, alphaByte));
        }
        else if (stage == 2 || stage == 3) {
            text2.setFillColor(Color(255, 255, 255, alphaByte));
            text22.setFillColor(Color(255, 255, 255, alphaByte));
        }
    }

    void draw(RenderWindow& window) {
        if (stage == 0 || stage == 1) {
            window.draw(text1);
        }
        else if (stage == 2 || stage == 3) {
            window.draw(text2);
            window.draw(text22);
        }

        if (waitingForName && !nameEntered) {
            inputText.setString(playerName + "_"); // blinking cursor effect
            window.draw(namePrompt);
            window.draw(inputText);
        }
    }

    void handleNameInput(const Event& event) {
        if (!waitingForName || nameEntered) return;

        if (event.type == Event::TextEntered && event.text.unicode < 128) {
            char typed = static_cast<char>(event.text.unicode);
            if (isalnum(typed) || typed == ' ') {
                if (playerName.length() < 15)
                    playerName += typed;
            }
            else if (event.text.unicode == 8 && !playerName.empty()) {
                playerName.pop_back();
            }
        }

        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter) {
            if (!playerName.empty()) {
                nameEntered = true;
            }
        }
    }

    bool isDone() const {
        return stage >= 4 && nameEntered;
    }

    string getPlayerName() const {
        return playerName;
    }
};

class MainMenu {
    string options[5] = { "New Game", "Load Game","Options" ,"LeaderBoard", "Exit"};
    string levels[5] = { "Level 1", "Level 2", "Level 3", "Boss Level", "back"};
    int selectedOption;
    Font font;
    TextureManager* textureManager;
    AudioManager* audioManager;
    Text optionTexts[5];
    Text levelTexts[5];
    Text credit;
    Sprite logo;
    Sprite background;
    bool levelSelector;

public:

    MainMenu(TextureManager* tex, AudioManager* aud) : selectedOption(0), textureManager(tex), audioManager(aud) {
        if (!font.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
            cout << "Error loading font" << endl;
        }
        for (int i = 0; i < 5; i++) {
            optionTexts[i].setFont(font);
            optionTexts[i].setString(options[i]);
            optionTexts[i].setCharacterSize(70);
            optionTexts[i].setFillColor(Color::Black);
            optionTexts[i].setPosition(400, 400 + i * 80);
        }

		for (int i = 0; i < 5; i++) {
			levelTexts[i].setFont(font);
			levelTexts[i].setString(levels[i]);
			levelTexts[i].setCharacterSize(60);
			levelTexts[i].setFillColor(Color::Black);
			levelTexts[i].setPosition(400, 400 + i * 80);
		}

        logo.setTexture(textureManager->getTexture("Utilities/MenuLogo.png"));
        logo.setPosition(344, 100);
        logo.setScale(2.f, 2.f);
        background.setTexture(textureManager->getTexture("Utilities/MenuBG.png"));
        background.setPosition(0, 0);

        credit.setFont(font);
		credit.setString("Created by: Unknown");
        credit.setCharacterSize(20);
		credit.setFillColor(Color::Black);
		credit.setPosition(400, 860);

        levelSelector = false;
    }

    void draw(RenderWindow& window) {

        window.draw(background);
        window.draw(logo);
		window.draw(credit);

        if (!levelSelector) {

            for (int i = 0; i < 5; i++) {
                if (i == selectedOption) {
                    optionTexts[i].setFillColor(Color::Yellow);
                }
                else {
                    optionTexts[i].setFillColor(Color::Black);
                }
                window.draw(optionTexts[i]);
            }
        }

        else {

			for (int i = 0; i < 5; i++) {
				if (i == selectedOption) {
					levelTexts[i].setFillColor(Color::Yellow);
				}
				else {
					levelTexts[i].setFillColor(Color::Black);
				}
				window.draw(levelTexts[i]);
			}
        }
    }

    int handleEvent(const sf::Event& event) {


        if (event.type == sf::Event::KeyPressed) {
			audioManager->getSound("Audio/Select.wav").play();
            if (event.key.code == sf::Keyboard::Up) {
                selectedOption = (selectedOption - 1 + 5) % 5;
            }
            else if (event.key.code == sf::Keyboard::Down) {
                selectedOption = (selectedOption + 1) % 5;
            }
            else if (event.key.code == sf::Keyboard::Enter) {
                return selectedOption; // returns 0, 1, 2, 3 or 4
            }
        }
        return -1; // No action
    }

	void setLevelSelector(bool value) {
		levelSelector = value;
	}

	bool isLevelSelector() const {
		return levelSelector;
	}
};