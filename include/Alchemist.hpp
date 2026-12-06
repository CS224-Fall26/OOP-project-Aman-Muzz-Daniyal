#ifndef ALCHEMIST_HPP
#define ALCHEMIST_HPP

#include <iostream>
#include <vector>
#include "Minigame.hpp"

using namespace std;

struct Potion{
    sf::Vector2f position;
    int colour;
    int shape;
};

// catch potions with the mouse, avoid the nafays
class Alchemist : public Minigame{
private:
    sf::Vector2f handPosition;
    vector<Potion> potions;
    vector<sf::Vector2f> nafayPositions;
    vector<sf::Vector2f> nafayVelocities;
    int coinsNeeded;
    int lastColour;
    int lastShape;
    int colourCombo;
    int shapeCombo;
    sf::Texture nafayTexture;

    Potion randomPotion() const;

public:
    Alchemist();
    Alchemist(float timeLimit, int coinsNeeded);

    void reset() override;
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window, const sf::Font& font) const override;
};

#endif
