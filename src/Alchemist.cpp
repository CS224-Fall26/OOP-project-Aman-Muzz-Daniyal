#include <iostream>
#include <cstdlib>
#include "Alchemist.hpp"

using namespace std;

Alchemist::Alchemist() : Alchemist(30.0f, 16){
}

Alchemist::Alchemist(float timeLimit, int coinsNeeded)
    : Minigame("Alchemist", "Get " + to_string(coinsNeeded) + " coins: catch potions with the mouse, avoid the Nafays!", timeLimit),
      handPosition(), potions(), nafayPositions(), nafayVelocities(), coinsNeeded(coinsNeeded),
      lastColour(-1), lastShape(-1), colourCombo(0), shapeCombo(0), nafayTexture(){
    nafayTexture.loadFromFile("assets/sprites/nafay.png");
    reset();
}

Potion Alchemist::randomPotion() const{
    Potion potion;
    potion.position = sf::Vector2f(60.0f + rand() % 840, 110.0f + rand() % 430);
    potion.colour = rand() % 3;
    potion.shape = rand() % 2;
    return potion;
}

void Alchemist::reset(){
    timeLeft = timeLimit;
    score = 0;
    finished = false;
    won = false;
    handPosition = sf::Vector2f(80.0f, 300.0f);
    lastColour = -1;
    lastShape = -1;
    colourCombo = 0;
    shapeCombo = 0;
    potions.clear();
    nafayPositions.clear();
    nafayVelocities.clear();
    for (int i = 0; i < 8; i += 1){
        potions.push_back(randomPotion());
    }
    for (int i = 0; i < 3; i += 1){
        nafayPositions.push_back(sf::Vector2f(400.0f + rand() % 460, 110.0f + rand() % 140)); // spawn at the top, away from the buttons
        nafayVelocities.push_back(sf::Vector2f(rand() % 2 == 0 ? 130.0f : -130.0f, rand() % 2 == 0 ? 100.0f : -100.0f));
    }
}

void Alchemist::handleInput(const sf::Event& event){
    if (event.type == sf::Event::MouseMoved){
        handPosition = sf::Vector2f((float)event.mouseMove.x, (float)event.mouseMove.y);
    }
}

void Alchemist::update(float dt){
    if (finished){
        return;
    }
    tickTimer(dt);
    sf::FloatRect handBox(handPosition.x - 14.0f, handPosition.y - 14.0f, 28.0f, 28.0f);
    for (int i = 0; i < (int)potions.size(); i += 1){
        sf::FloatRect potionBox(potions[i].position.x - 12.0f, potions[i].position.y - 12.0f, 24.0f, 24.0f);
        if (handBox.intersects(potionBox)){
            score += 1;
            colourCombo = (potions[i].colour == lastColour) ? colourCombo + 1 : 1;
            shapeCombo = (potions[i].shape == lastShape) ? shapeCombo + 1 : 1;
            lastColour = potions[i].colour;
            lastShape = potions[i].shape;
            if (colourCombo == 5 || shapeCombo == 5){ // combo bonus
                score += 10;
                colourCombo = 0;
                shapeCombo = 0;
            }
            potions[i] = randomPotion();
        }
    }
    for (int i = 0; i < (int)nafayPositions.size(); i += 1){
        nafayPositions[i] += nafayVelocities[i] * dt;
        if (nafayPositions[i].x < 40.0f || nafayPositions[i].x > 884.0f){
            nafayVelocities[i].x = -nafayVelocities[i].x;
        }
        if (nafayPositions[i].y < 90.0f || nafayPositions[i].y > 512.0f){
            nafayVelocities[i].y = -nafayVelocities[i].y;
        }
        if (handBox.intersects(sf::FloatRect(nafayPositions[i].x, nafayPositions[i].y, 36.0f, 48.0f))){
            finish(score >= coinsNeeded);
            return;
        }
    }
    if (timeLeft <= 0.0f){
        finish(score >= coinsNeeded);
    }
}

void Alchemist::draw(sf::RenderWindow& window, const sf::Font& font) const{
    sf::RectangleShape room(sf::Vector2f(880.0f, 470.0f));
    room.setPosition(40.0f, 90.0f);
    room.setFillColor(sf::Color(45, 35, 75));
    window.draw(room);

    sf::Color colours[3] = {sf::Color(220, 60, 60), sf::Color(60, 180, 90), sf::Color(80, 140, 240)};
    sf::CircleShape potion(12.0f);
    for (int i = 0; i < (int)potions.size(); i += 1){
        potion.setPointCount(potions[i].shape == 0 ? 30 : 3); // circle or triangle
        potion.setPosition(potions[i].position.x - 12.0f, potions[i].position.y - 12.0f);
        potion.setFillColor(colours[potions[i].colour]);
        window.draw(potion);
    }
    sf::RectangleShape nafay(sf::Vector2f(36.0f, 48.0f));
    nafay.setTexture(&nafayTexture);
    sf::Text nafayLabel("Nafay", font, 11);
    for (int i = 0; i < (int)nafayPositions.size(); i += 1){
        nafay.setPosition(nafayPositions[i]);
        window.draw(nafay);
        nafayLabel.setPosition(nafayPositions[i].x + 2.0f, nafayPositions[i].y - 15.0f);
        window.draw(nafayLabel);
    }
    sf::CircleShape hand(14.0f);
    hand.setOrigin(14.0f, 14.0f);
    hand.setPosition(handPosition);
    hand.setFillColor(sf::Color(240, 210, 170));
    window.draw(hand);

    sf::Text hud("Coins: " + to_string(score) + " / " + to_string(coinsNeeded) + "     Time: " + to_string((int)timeLeft) + "s     5 in a row of one colour or shape = +10", font, 18);
    hud.setFillColor(sf::Color(240, 200, 80));
    hud.setPosition(40.0f, 55.0f);
    window.draw(hud);
}
