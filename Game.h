#pragma once
#include <SFML/Graphics.hpp>
#include "levelManager.h"
#include "textureManager.h"
#include "AudioManager.h"
#include "CharacterManager.h"
#include "LeaderBoard.h"
#include "MainMenu.h"
#include "LoadingScreens.h"
#include "HUD.h"
#include "EnemyManager.h"

using namespace std;
using namespace sf;

class Game {
private:
    sf::RenderWindow window;
    LevelManager* levelManager;
    CharacterManager* characterManager;
    EnemyManager* enemyManager;
    ProjectileManager* projectileManager;
    LeaderBoard* leaderboard;
    HUD* hud;
    MainMenu* mainMenu;
    LoadingScreen* loadingScreen;
    IntroManager* intro;
    TextureManager textureManager;
    AudioManager audioManager;
    bool showIntro;
    bool isPlaying;
    bool isMenuOpen;
    bool showLeaderBoard;
    int currentState;
    float scroll;
    string playerName;
    int score;

    //For level completion
    Text levelCompletedText;
    Font gameFont;
    Clock flashClock; 
    bool showLevelCompleted;
    Clock levelCompletionTimer;
    bool levelCompletionInProgress = false;


public:
    Game();
    ~Game();

    void run();
    void processEvents();
    void update();
    void render();
    void handleMenu();
    void startNewGame(int levelNum, int s = 0);
    void loadGame();
	void options();
    void closeWindow();
    void saveGame();

    void setMenuOpen(bool open);
};

Game::Game() : window(VideoMode(Global::screenX(), Global::screenY()), "Sonic the Hedgehog-OOP", Style::Close) {
    window.setFramerateLimit(60);
    enemyManager = nullptr;
    projectileManager = nullptr;
    leaderboard = new LeaderBoard(&textureManager);
    hud = nullptr;
    characterManager = nullptr;
    levelManager = nullptr;
    mainMenu = new MainMenu(&textureManager, &audioManager);
    intro = new IntroManager();
    loadingScreen = new LoadingScreen();
    isPlaying = false;
    isMenuOpen = true;
    currentState = 1; // 0: Menu, 1: Game
    scroll = 0;
    showIntro = true;
    showLeaderBoard = false;
    score = 0;
    audioManager.preloadAllGameSounds();

    //Initialize level completed text
    if (!gameFont.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
        std::cout << "Failed to load font for level completion text!" << std::endl;
    }
    levelCompletedText.setFont(gameFont);
    levelCompletedText.setString("LEVEL COMPLETED!");
    levelCompletedText.setCharacterSize(72);
    levelCompletedText.setFillColor(Color::White); 

    //Center the text on screen
    FloatRect textRect = levelCompletedText.getLocalBounds();
    levelCompletedText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    levelCompletedText.setPosition(Vector2f(Global::screenX() / 2.0f, Global::screenY() / 2.0f - 100));

    showLevelCompleted = false;
    srand(time(0));
}

Game::~Game() {

    if (levelManager) delete levelManager;
    if (characterManager) delete characterManager;
    if (enemyManager) delete enemyManager;
    if (projectileManager) delete projectileManager;
    if (leaderboard) delete leaderboard;
    if (hud) delete hud;
    if (mainMenu) delete mainMenu;
    if (loadingScreen) delete loadingScreen;
    if (intro) delete intro;
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            saveGame();
            window.close();
        }

        if (showIntro) {
            if (!audioManager.isMusicPlaying("Audio/Music/MenuMusic.mp3")) {
                audioManager.playMusic("Audio/Music/MenuMusic.mp3");
            }
            intro->handleNameInput(event);
            continue;
        }

        if (isMenuOpen && mainMenu) {
            int menuResult = mainMenu->handleEvent(event);
            if (menuResult != -1) {
                switch (menuResult) {

                case 0:
                    if (!mainMenu->isLevelSelector()) {
                        mainMenu->setLevelSelector(true);
                    }
                    else {
                        startNewGame(1);
                        setMenuOpen(false);
                    }
                    break;
                case 1:
                    if (!mainMenu->isLevelSelector()) {
                        loadGame();
                    }
                    else {
                        startNewGame(2);
                        setMenuOpen(false);
                    }
                    break;
                case 2:
                    if (!mainMenu->isLevelSelector()) {
                        options();
                    }
                    else {
                        startNewGame(3);
                        setMenuOpen(false);
                    }
                    break;
                case 3:
                    if (!mainMenu->isLevelSelector()) {
                        showLeaderBoard = true;
                        isMenuOpen = false;
                    }
                    else {
                        startNewGame(4);
                        setMenuOpen(false);
                    }
                    break;
                case 4:
                    if (!mainMenu->isLevelSelector()) {
                        exit(0);
                    }
                    else {
                        mainMenu->setLevelSelector(false);
                        setMenuOpen(true);
                    }
                
                    break;
                }
            }
        }
    }
}

void Game::update() {

    if (showIntro) {
        intro->update();
        if (intro->isDone()) {
            playerName = intro->getPlayerName();
            showIntro = false;
            isMenuOpen = true;
        }
        return;
    }

    if (isPlaying) {

        //Flashing text
        if (showLevelCompleted) {
            bool isVisible = (static_cast<int>(flashClock.getElapsedTime().asMilliseconds() / 250) % 2) == 0;
            levelCompletedText.setFillColor(Color(255, 255, 255, isVisible ? 255 : 0));
        }

        int currentLevelNum = levelManager->getCurrentLevel();
        string levelMusicFile = "Audio/Music/Level" + to_string(currentLevelNum) + ".mp3";

        //Level music handling
        if (!audioManager.isMusicPlaying(levelMusicFile)) {
            audioManager.stopMusic(); //Stop any currently playing music
            audioManager.playMusic(levelMusicFile); //Play level-specific music
        }

        levelManager->update();
        bool wasCompleted = characterManager->getCompleted();

        characterManager->update(scroll, levelManager->getLevel());
        enemyManager->update(characterManager, scroll, projectileManager, levelManager->getLevel());
        projectileManager->update(characterManager, scroll);
        hud->update(characterManager, levelManager->getCurrentLevel());

        //When game is completed
        if (!wasCompleted && characterManager->getCompleted()) {

            levelCompletionInProgress = true;
            showLevelCompleted = true;
            flashClock.restart();
            levelCompletionTimer.restart();
        }
        if (levelCompletionInProgress && levelCompletionTimer.getElapsedTime().asSeconds() >= 3.0f) {
            showLevelCompleted = false;
            levelCompletionInProgress = false;

            int level = levelManager->getCurrentLevel();
            level++;
            score += hud->getScore();

            loadingScreen->setProgress(0.0f);
            window.clear();
            loadingScreen->draw(window);
            window.display();

            delete characterManager;
            delete levelManager;
            delete hud;
            characterManager = nullptr;
            levelManager = nullptr;
            hud = nullptr;

            loadingScreen->setProgress(0.5f);
            window.clear();
            loadingScreen->draw(window);
            window.display();

            if (level > 4) {
                isPlaying = false;
                isMenuOpen = true;
                if (mainMenu) {
                    delete mainMenu;
                }
                mainMenu = new MainMenu(&textureManager, &audioManager);
                leaderboard->add(playerName, score);
                leaderboard->saveToFile();
            }
            else {
                startNewGame(level, score);
            }
        }
        else if (levelCompletionInProgress) {
            return;
        }


        else if (characterManager && characterManager->getHealthPoints() <= 0) {
            isPlaying = false;
            isMenuOpen = true;
            if (mainMenu) {
                delete mainMenu;
            }
            mainMenu = new MainMenu(&textureManager, &audioManager);
            score += hud->getScore();
            leaderboard->add(playerName, score);
            leaderboard->saveToFile();

            delete characterManager;
            characterManager = nullptr;
            delete levelManager;
            levelManager = nullptr;
            delete hud;
            hud = nullptr;
            delete enemyManager;
            enemyManager = nullptr;
            delete projectileManager;
            projectileManager = nullptr;
        }
    }

    if (showLeaderBoard) {
        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
            showLeaderBoard = false;
            isMenuOpen = true;
        }
    }
}


void Game::render() {
    window.clear();
    if (isPlaying) {
        levelManager->draw(window, scroll);
        characterManager->draw(window, scroll * 2);
        //leaderboard->draw(window);    
        enemyManager->draw(window, scroll);
        projectileManager->draw(window, scroll);
        hud->draw(window, levelManager->getCurrentLevel());

        if (showLevelCompleted) {
            window.draw(levelCompletedText);
        }
    }
    else if (showIntro) {
        intro->draw(window);
    }
    else if (isMenuOpen) {
        mainMenu->draw(window);
    }
    else if (showLeaderBoard) {
        leaderboard->draw(window);
    }
    window.display();
}

void Game::startNewGame(int levelNum, int s) {

    audioManager.stopMusic();
    //Show loading screen at 0% progress
    loadingScreen->setProgress(0.0f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Clean up previous resources (20% progress)
    if (levelManager) delete levelManager;
    if (characterManager) delete characterManager;
    if (projectileManager) delete projectileManager;
    if (hud) delete hud;
    if (enemyManager) delete enemyManager;
    loadingScreen->setProgress(0.2f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Create level manager (40% progress) - potentially slow operation
    levelManager = new LevelManager(levelNum, &textureManager);
    characterManager = new CharacterManager(&textureManager, &audioManager);
    if (levelNum == 2) characterManager->setFactor(0.7f);
    else if (levelNum == 3) characterManager->setGravity(0.3f);
    enemyManager = new EnemyManager(&textureManager, &audioManager, levelManager->getLevel());
    projectileManager = new ProjectileManager();
    if (hud) {
        delete hud;
        hud = nullptr;
    }
    hud = new HUD(&textureManager);

    //leaderboard = new LeaderBoard();
    hud->setScore(s);
    loadingScreen->setProgress(0.8f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Final setup (100% progress)
    scroll = 0;
    isPlaying = true;
    currentState = 1;
    characterManager->getCurrentCharacter()->setPosition(Position2f{ 250, 400 });
    loadingScreen->setProgress(1.0f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    // Small delay to show 100% completion
    sf::sleep(sf::milliseconds(1000));


}


void Game::loadGame() {

    ifstream in("SaveFiles/General.txt");

    int levelNum = 1;
    in >> levelNum;

    int size = 0;
    if (levelNum == 1) size = 20;
    else if (levelNum == 2) size = 25;

    int* seq = new int[size]();

    for (int i = 0; i < size; i++) {
        in >> seq[i];
    }

    audioManager.stopMusic();
    //Show loading screen at 0% progress
    loadingScreen->setProgress(0.0f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Clean up previous resources (20% progress)
    if (levelManager) delete levelManager;
    if (characterManager) delete characterManager;
    if (projectileManager) delete projectileManager;
    if (hud) delete hud;
    if (enemyManager) delete enemyManager;
    loadingScreen->setProgress(0.2f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Create level manager (40% progress) - potentially slow operation
    if (levelNum == 1 || levelNum == 2) {
        levelManager = new LevelManager(levelNum, &textureManager, seq);
    }
    else {
        levelManager = new LevelManager(levelNum, &textureManager);
    }
    characterManager = new CharacterManager(&textureManager, &audioManager);
    characterManager->loadData(scroll);
    cout << "scroll: " << scroll;
    this->scroll = scroll;
    if (levelNum == 2) characterManager->setFactor(0.7f);
    else if (levelNum == 3) characterManager->setGravity(0.3f);
    enemyManager = new EnemyManager(&textureManager, &audioManager, levelManager->getLevel());
    projectileManager = new ProjectileManager();
    if (hud) {
        delete hud;
        hud = nullptr;
    }
    hud = new HUD(&textureManager);

    //leaderboard = new LeaderBoard();
    hud->setScore(0);
    loadingScreen->setProgress(0.8f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    //Final setup (100% progress)
    //scroll = 0;
    isPlaying = true;
    currentState = 1;
    characterManager->getCurrentCharacter()->setPosition(Position2f{ 250, 400 });
    loadingScreen->setProgress(1.0f);
    window.clear();
    loadingScreen->draw(window);
    window.display();

    // Small delay to show 100% completion
    sf::sleep(sf::milliseconds(1000));
    delete[] seq;

}

void Game::options() {

    bool inOptionsMenu = true;
    Text musicToggleText;
    Text backText;
    Font optionsFont;
    int selectedOption = 0;

    if (!optionsFont.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
        std::cout << "Failed to load font for options menu!" << std::endl;
        return;
    }


    musicToggleText.setFont(optionsFont);
    musicToggleText.setString(audioManager.isMuted() ? "Music: OFF" : "Music: ON");
    musicToggleText.setCharacterSize(50);
    musicToggleText.setPosition(430, 350);


    backText.setFont(optionsFont);
    backText.setString("Back");
    backText.setCharacterSize(50);
    backText.setPosition(430, 450);


    while (inOptionsMenu && window.isOpen()) {

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    selectedOption = (selectedOption - 1 + 2) % 2;
                    audioManager.getSound("Audio/Select.wav").play();
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    selectedOption = (selectedOption + 1) % 2;
                    audioManager.getSound("Audio/Select.wav").play();
                }
                else if (event.key.code == sf::Keyboard::Enter) {
                    if (selectedOption == 0) {

                        audioManager.toggleMute();
                        musicToggleText.setString(audioManager.isMuted() ? "Music: OFF" : "Music: ON");
                        audioManager.getSound("Audio/Select.wav").play();
                    }
                    else if (selectedOption == 1) {

                        inOptionsMenu = false;
                    }
                }
                else if (event.key.code == sf::Keyboard::Escape) {
                    inOptionsMenu = false;
                }
            }
        }


        if (selectedOption == 0) {
            musicToggleText.setFillColor(Color::Yellow);
            backText.setFillColor(Color::White);
        }
        else {
            musicToggleText.setFillColor(Color::White);
            backText.setFillColor(Color::Yellow);
        }


        window.clear();

        window.draw(musicToggleText);
        window.draw(backText);

        window.display();
    }
}


void Game::setMenuOpen(bool open) {
    isMenuOpen = open;

    if (!open && isPlaying) {
        audioManager.stopMusic();
    }
}

void Game::closeWindow() {
    window.close();
}

void Game::saveGame() {
    if (characterManager) {
        characterManager->saveData(scroll);
    }
    if (levelManager && (levelManager->getCurrentLevel() == 1 || levelManager->getCurrentLevel() == 2)) {
        levelManager->saveData();
    }
}
