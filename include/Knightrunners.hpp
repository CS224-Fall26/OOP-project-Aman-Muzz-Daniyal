#ifndef KNIGHTRUNNERS_HPP
#define KNIGHTRUNNERS_HPP

#include <iostream>
#include <vector>
#include "Minigame.hpp"

using namespace std;

// race against sir asadullah, jump the fences
class Knightrunners : public Minigame{
private:
    float playerX;
    float playerHeight;
    float jumpSpeed;
    float stunTime;
    float rivalX;
    float rivalSpeed;
    vector<float> fences;
    int nextFence;
    sf::Texture rivalTexture;

public:
    Knightrunners();
    Knightrunners(float timeLimit, float rivalSpeed);

    void reset() override;
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window, const sf::Font& font) const override;
};

#endif
