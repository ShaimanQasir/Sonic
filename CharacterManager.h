#pragma once
#include "PlayableCharacters.h"
#include "utilities.h"

using namespace std;
using namespace sf;

class CharacterManager {
	
	Character* characters[4];
	int currentCharacter;
	int inactiveCharacter;
	int healthPoints;
	int rings;
	int maxInvincibility;
	Clock InvincibilityTimer;
	Clock switchTimer;
	FollowMechanic followMechanic;
	AudioManager* audioManager;
	bool completed;
	bool hit;
	int kills;
	bool invincible;

	//Cheat Code
	bool shadowActive = false;
	Clock cheatTimer;
	string cheatInput = "";
	Clock cheatInputTimer;

public:
	CharacterManager(TextureManager* tex, AudioManager* aud) : audioManager(aud) {
		characters[0] = new Sonic(tex, aud);
		characters[1] = new Knuckles(tex, aud);
		characters[2] = new Tails(tex, aud);
		characters[3] = new Shadow(tex, aud);
		currentCharacter = 0;
		shadowActive = false;

		healthPoints = 3;
		maxInvincibility = 180;
		rings = 0;
		completed = false;
		hit = false;
		kills = 0;
	}

	~CharacterManager() {
		for (int i = 0; i < 4; i++) {
			delete characters[i];
		}
	}

	void saveData(float scroll) {
		ofstream out("SaveFiles/CharacterManager.txt");
		if (out.is_open()) {
			out << currentCharacter << " "
				<< inactiveCharacter << " "
				<< healthPoints << " "
				<< rings << " "
				<< maxInvincibility << " "
				<< completed << " "
				<< ((hit) ? '1' : '0') << " "
				<< kills << " "
				<< ((invincible) ? '1' : '0') << " "
				<< scroll << " ";
			out.close();
		}
		else {
			cout << "Failed to open CharacterManager.txt for writing!" << endl;
		}
		out.close();

		for (int i = 0; i < 3; ++i) {
			ofstream charOut("SaveFiles/Character_" + to_string(i) + ".txt");
			characters[i]->saveData(charOut);  // Assuming Character's save() writes in a fixed order
			charOut.close();
		}

		ofstream followOut("SaveFiles/FollowMechanic.txt");
		followMechanic.saveData(followOut);  // Assuming FollowMechanic's save() writes in a fixed order
		followOut.close();
		cout << "saved" << endl;
	}

	void loadData(float& scroll) {
		ifstream in("SaveFiles/CharacterManager.txt");
		if (in.is_open()) {
			int hitInt, invincibleInt; // Temporary ints for bools
			in >> currentCharacter
				>> inactiveCharacter
				>> healthPoints
				>> rings
				>> maxInvincibility
				>> completed
				>> hitInt
				>> kills
				>> invincibleInt
				>> scroll;

			hit = (hitInt != 0);
			invincible = (invincibleInt != 0);

			in.close();
		}
		else {
			cout << "Failed to open CharacterManager.txt for reading!" << endl;
		}

		for (int i = 0; i < 3; ++i) {
			ifstream charIn("SaveFiles/Character_" + to_string(i) + ".txt");
			if (charIn.is_open()) {
				characters[i]->loadData(charIn); // Make sure loadData exists
				charIn.close();
			}
			else {
				cout << "Failed to open Character_" + to_string(i) + ".txt for reading!" << endl;
			}
		}

		ifstream followIn("SaveFiles/FollowMechanic.txt");
		if (followIn.is_open()) {
			followMechanic.loadData(followIn); // Make sure loadData exists
			followIn.close();
		}
		else {
			cout << "Failed to open FollowMechanic.txt for reading!" << endl;
		}

		cout << "loaded" << endl;
	}


	Character* getCurrentCharacter() const {
		return characters[currentCharacter];
	}

	void incKills() {
		kills++;
	}


	int getKills() {
		return kills;
	}

	int getCurrentCharacterIdx() const {
		return currentCharacter;
	}

	void takeDamage() {
		if (InvincibilityTimer.getElapsedTime().asSeconds() * 60 > maxInvincibility) {
			healthPoints--;
			//Bounces back after taking damage
			bounceBack();
			characters[currentCharacter]->getAnimation()->setFrameCount(0);
			InvincibilityTimer.restart();
			
		}
	}

	int getHealthPoints() const {
		return healthPoints;
	}

	void switchCharacter() {
		switchTimer.restart();
		inactiveCharacter = currentCharacter;
		currentCharacter = (currentCharacter + 1) % 3;
	}

	void bounceBack() {


		characters[currentCharacter]->setVelY(-10.0f); 
		float directionMultiplier = (characters[currentCharacter]->getDirection() == 1) ? -1.0f : 1.0f;

		characters[currentCharacter]->setVelX(7.0f * directionMultiplier); 
		audioManager->getSound("Audio/PlayerHit.wav").play();
		characters[currentCharacter]->setState(0);
		characters[currentCharacter]->getAnimation()->setCurrentFrame(2);
		characters[currentCharacter]->getAnimation()->setFrameCount(2);
		characters[currentCharacter]->getAnimation()->setFrameDelay(120);
	}


	void update(float& scroll, Level* lvl) {

		//CHECK FOR CHEATS MWAHAHAHAHHA
		checkCheatCode();
		if (shadowActive && cheatTimer.getElapsedTime().asSeconds() >= 15.0f) {
			deactivateShadow();
		}
		///////////////////////////////////////

		if (characters[currentCharacter]->getPosition().y >= 900 - 120 - 70) {
			healthPoints = 0;
		}

		//Damage flashing added
		if (InvincibilityTimer.getElapsedTime().asSeconds() * 60 < maxInvincibility) {
			int flashInterval = 10; 
			bool isVisible = (static_cast<int>(InvincibilityTimer.getElapsedTime().asSeconds() * 60) / flashInterval) % 2 == 0;
			characters[currentCharacter]->setVisible(isVisible); 
		}
		else {
			characters[currentCharacter]->setVisible(true); 
		}
		Character* character = characters[currentCharacter];
		BlockIndex index = getBlockIndexFromPosition(Position2f{ character->getPosition().x + (scroll * 2) + character->getVelX(), character->getPosition().y + character->getVelY()});
		int* collisionType = checkTileCollision(character->getBoundingBox(), index, lvl, scroll, character->getVelX(), character->getVelY());

		characters[currentCharacter]->update(scroll, lvl, currentCharacter == 2);
		
		if (collisionType[4] == 1) { 
			rings++; 
			audioManager->getSound("Audio/Ring.wav").play();
		}
		if (collisionType[5] == 1) {
			initiatePowerUp();
		}
		if (collisionType[6] == 1) {
			healthPoints++;
		}
		if (collisionType[7] == 1 && InvincibilityTimer.getElapsedTime().asSeconds() * 60 > maxInvincibility) {
			InvincibilityTimer.restart();
			audioManager->getSound("Audio/Spikes.wav").play();
			bounceBack();
			healthPoints--;
		}

		//Punching
		if (collisionType[8] == 1 && (currentCharacter == 1 || currentCharacter == 3)) {
			characters[currentCharacter]->setState(4);
			characters[currentCharacter]->updateSprite();

			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY][index.blockX + 2].setType(0);
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 1][index.blockX + 2].setType(0);
		}
		if (collisionType[9] == 1 && !hit) {
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 1][index.blockX + 2].postAnimation();
			hit = true;
			audioManager->getSound("Audio/SignPost.wav").play();
			audioManager->getSound("Audio/ScoreTotal.wav").play();

			completed = true;
		}
		if (InvincibilityTimer.getElapsedTime().asSeconds() * 60 > maxInvincibility && maxInvincibility != 60) {
			maxInvincibility = 60;
		}

		int blockType = lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 2].getType();

		if (blockType == 10) {
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 2].activateAnimation();
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 3].activateAnimation();
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 4].activateAnimation();
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 5].activateAnimation();
			lvl->getChunks()[index.chunkIndex]->getBlocks()[index.blockY + 2][index.blockX + 6].activateAnimation();
		}

		followMechanic.updateBuffer(
			characters[currentCharacter]->getPosition().x + scroll * 2,
			characters[currentCharacter]->getPosition().y,
			characters[currentCharacter]->getState(),
			characters[currentCharacter]->isOnGround(),
			characters[currentCharacter]->getDirection()
		);

		int delay = 30;
		if (characters[currentCharacter]->getState() == 5 && (currentCharacter == 2 || currentCharacter == 5)) {
			delay = 1;
		}

		LeaderFrameSnapshot follower1Snapshot = followMechanic.getDelayedSnapshot(delay);  //5 frames behind
		LeaderFrameSnapshot follower2Snapshot = followMechanic.getDelayedSnapshot((delay != 1) ? delay + 10 : delay); //10 frames behind


		characters[(currentCharacter + 1) % 3]->updateFollower(lvl, characters[currentCharacter], follower1Snapshot, scroll * 2, currentCharacter == 2, false);
		characters[(currentCharacter + 2) % 3]->updateFollower(lvl, characters[currentCharacter], follower2Snapshot, scroll * 2, currentCharacter == 2, true);

		//Character Switching Sounds
        if (Keyboard::isKeyPressed(Keyboard::Z) && switchTimer.getElapsedTime().asSeconds() > 1.f && !shadowActive) {  
           switchCharacter();  
           String characterName;  
           if (currentCharacter == 0) {  
               characterName = "Sonic";  
           }  
           else if (currentCharacter == 1) {  
               characterName = "Knuckles";  
           }  
           else {  
               characterName = "Tails";  
           }  
           audioManager->getSound("Audio/" + characterName + "Main.mp3").play();  
           switchTimer.restart();  
        }
	}

	void draw(RenderWindow& window, float scroll) {

		if (shadowActive) {
			characters[currentCharacter]->draw(window, scroll);
		}

		characters[(currentCharacter + 1) % 3]->draw(window);
		characters[(currentCharacter + 2) % 3]->draw(window);
		characters[currentCharacter]->draw(window);
	}

	int getRings() const {
		return rings;
	}

	void initiatePowerUp() {
		if (currentCharacter == 0) {
			characters[currentCharacter]->setMaxVelX(12.f);
		}
		else if (currentCharacter == 1) {
			maxInvincibility = 900;
			InvincibilityTimer.restart();
		}
		else if (currentCharacter == 2) {
			characters[currentCharacter]->setAbilityTimer(11000);
		}
	}

	bool getCompleted() const {
		return completed;
	}

	void setFactor(float f) {
		for (int i = 0; i < 4; i++) {
			characters[i]->setFactor(f);
		}
	}

	void setGravity(float g) {
		for (int i = 0; i < 4; i++) {
			characters[i]->setGravity(g);
		}
	}

	/////////**********************---CHEAT CODE CONDITIONS---*********************//////////
	bool isShadowActive() const {
		return shadowActive;
	}
	void activateShadow() {
		if (!shadowActive) {
			shadowActive = true;
			cheatTimer.restart();

			//Disable the rest of the characters
			for (int i = 0; i < 3; i++) {
				characters[i]->setVisible(false);
			}
			characters[3]->setPosition(characters[currentCharacter]->getPosition());

			inactiveCharacter = currentCharacter;
			currentCharacter = 3; 

			
		}
	}
	void deactivateShadow() {
		if (shadowActive) {
			shadowActive = false;
			currentCharacter = inactiveCharacter;
			//Enable all characters
			for (int i = 0; i < 3; i++) {
				characters[i]->setVisible(true);
			}
		}
	}

	void checkCheatCode() {

		if (cheatInputTimer.getElapsedTime().asSeconds() > 1.0f && !cheatInput.empty()) {
			cheatInput = "";
		}

		static bool oPressed = false;
		static bool pPressed = false;
		static bool sPressed = false;

		if (Keyboard::isKeyPressed(Keyboard::O)) {
			if (!oPressed) {  
				if (cheatInput == "O") {
					cheatInput = "OO";
					cheatInputTimer.restart();
				}
				else if (cheatInput == "") {
					cheatInput = "O";
					cheatInputTimer.restart();
				}
				oPressed = true;
			}
		}
		else {
			oPressed = false;  
		}

		if (Keyboard::isKeyPressed(Keyboard::P)) {
			if (!pPressed && cheatInput == "OO") {
				cheatInput = "OOP";
				cheatInputTimer.restart();
				pPressed = true;
			}
		}
		else {
			pPressed = false;
		}

		if (Keyboard::isKeyPressed(Keyboard::S)) {
			if (!sPressed && cheatInput == "OOP") {
				activateShadow();
				cheatInput = "";
				sPressed = true;
			}
		}
		else {
			sPressed = false;
		}
	}

	
};
