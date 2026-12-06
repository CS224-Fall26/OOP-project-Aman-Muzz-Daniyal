#include <iostream>
#include <cstdlib>
#include "Knightrunners.hpp"
#include "CharacterSprite.hpp"

using namespace std;

const float FINISH_X = 860.0f;
const float PLAYER_LANE = 400.0f;
const float RIVAL_LANE = 500.0f;

Knightrunners::Knightrunners() : Knightrunners(20.0f, 85.0f){
}

Knightrunners::Knightrunners(float timeLimit, float rivalSpeed)
    : Minigame("Knightrunners", "Race Sir Asadullah! Press Space to jump the fences.", timeLimit),
      playerX(0.0f), playerHeight(0.0f), jumpSpeed(0.0f), stunTime(0.0f), rivalX(0.0f), rivalSpeed(rivalSpeed), fences(), nextFence(0), rivalTexture(){
    rivalTexture.loadFromFile("assets/sprites/asad.png");
    reset();
}

void Knightrunners::reset(){
    timeLeft = timeLimit;
    score = 0;
    finished = false;
    won = false;
    playerX = 40.0f;
    playerHeight = 0.0f;
    jumpSpeed = 0.0f;
    stunTime = 0.0f;
    rivalX = 40.0f;
    nextFence = 0;
    fences.clear();
    for (int i = 0; i < 6; i += 1){
        fences.push_back(190.0f + i * 120.0f + rand() % 20);
    }
}

void Knightrunners::handleInput(const sf::Event& event){
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space && playerHeight == 0.0f){
        jumpSpeed = 600.0f;
    }
}

void Knightrunners::update(float dt){
    if (finished){
        return;
    }
    tickTimer(dt);
    rivalX += rivalSpeed * dt;
    playerHeight += jumpSpeed * dt;
    jumpSpeed -= 1400.0f * dt;
    if (playerHeight <= 0.0f){
        playerHeight = 0.0f;
        jumpSpeed = 0.0f;
    }
    if (stunTime > 0.0f){
        stunTime -= dt;
    }
    else{
        playerX += (playerHeight > 0.0f ? 80.0f : 130.0f) * dt; // slower in the air so spamming jump doesn't work
    }
    // hitting a fence stops you for a second
    if (nextFence < (int)fences.size()){
        if (playerX + 5.0f > fences[nextFence] + 14.0f){
            score += 1;
            nextFence += 1;
        }
        else if (playerX + 25.0f > fences[nextFence] && playerHeight < 25.0f){
            stunTime = 1.0f;
            nextFence += 1;
        }
    }
    if (playerX >= FINISH_X){
        finish(true);
    }
    else if (rivalX >= FINISH_X || timeLeft <= 0.0f){
        finish(false);
    }
}

void Knightrunners::draw(sf::RenderWindow& window, const sf::Font& font) const{
    sf::RectangleShape sky(sf::Vector2f(880.0f, 230.0f));
    sky.setPosition(40.0f, 90.0f);
    sky.setFillColor(sf::Color(110, 180, 230));
    window.draw(sky);
    sf::RectangleShape road(sf::Vector2f(880.0f, 240.0f));
    road.setPosition(40.0f, 320.0f);
    road.setFillColor(sf::Color(70, 70, 80));
    window.draw(road);
    sf::RectangleShape finishLine(sf::Vector2f(10.0f, 240.0f));
    finishLine.setPosition(FINISH_X + 30.0f, 320.0f);
    window.draw(finishLine);

    sf::RectangleShape fence(sf::Vector2f(14.0f, 25.0f));
    fence.setFillColor(sf::Color(140, 90, 40));
    for (int i = 0; i < (int)fences.size(); i += 1){
        fence.setPosition(fences[i], PLAYER_LANE - 25.0f);
        window.draw(fence);
    }
    sf::RectangleShape rival(sf::Vector2f(36.0f, 54.0f));
    rival.setPosition(rivalX, RIVAL_LANE - 54.0f);
    rival.setTexture(&rivalTexture);
    window.draw(rival);
    sf::Text rivalLabel("Sir Asadullah", font, 12);
    rivalLabel.setPosition(rivalX - 20.0f, RIVAL_LANE + 5.0f);
    window.draw(rivalLabel);
    if (playerSprite != nullptr){
        playerSprite->draw(window, playerX + 15.0f, PLAYER_LANE - playerHeight, 0.75f / playerSprite->getScale());
    }

    sf::Text hud("Fences jumped: " + to_string(score) + "      Time: " + to_string((int)timeLeft) + "s", font, 20);
    hud.setFillColor(sf::Color(240, 200, 80));
    hud.setPosition(40.0f, 55.0f);
    window.draw(hud);
}
