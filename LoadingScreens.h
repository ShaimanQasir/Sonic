#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace sf;

class LoadingScreen {
private:
    Font font;
    Text loadingText;
    RectangleShape background;
    RectangleShape progressBarBackground;
    RectangleShape progressBar;
    float progress; 

public:
    LoadingScreen() : progress(0.0f) {
        if (!font.loadFromFile("Data/Fonts/RasterForgeRegular-JpBgm.ttf")) {
            std::cout << "Failed to load font" << std::endl;
        }

        loadingText.setFont(font);
        loadingText.setString("Loading Assets...");
        loadingText.setCharacterSize(50);
        loadingText.setFillColor(Color::White);
        loadingText.setStyle(Text::Bold);
        loadingText.setPosition(320, 250); 

        background.setSize(Vector2f(1200, 800)); 
        background.setFillColor(Color(0, 0, 0, 200)); 

        progressBarBackground.setSize(Vector2f(600, 30));
        progressBarBackground.setFillColor(Color(100, 100, 100, 200)); 
        progressBarBackground.setPosition(300, 350); 
        progressBarBackground.setOutlineThickness(2);
        progressBarBackground.setOutlineColor(Color::White);

        progressBar.setSize(Vector2f(0, 30)); 
        progressBar.setFillColor(Color(0, 255, 50)); 
        progressBar.setPosition(300, 350); 
    }

    void setProgress(float newProgress) {
        progress = newProgress;
        if (progress < 0.0f) progress = 0.0f;
        if (progress > 1.0f) progress = 1.0f;

        progressBar.setSize(Vector2f(600 * progress, 30));
    }

    void draw(RenderWindow& window) {
        window.draw(background);
        window.draw(loadingText);
        window.draw(progressBarBackground);
        window.draw(progressBar);
    }
};
