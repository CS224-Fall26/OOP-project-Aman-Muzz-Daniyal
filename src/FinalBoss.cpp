#include <iostream>
#include "FinalBoss.hpp"
#include "CombatAction.hpp"
using namespace std;

FinalBoss::FinalBoss() : MiniBoss("Shadow Lord", Stats(11, 8, 4, 15), sf::Color(90, 40, 120), 300, 500, "Shadow Bolt", 30, 4){
    getSprite().setScale(1.0);
    getSprite().loadTexture("assets/sprites/shadow_lord.png");
}

FinalBoss::FinalBoss(const string& name) : MiniBoss(name, Stats(11, 8, 4, 15), sf::Color(90, 40, 120), 300, 500, "Shadow Bolt", 30, 4){
    getSprite().setScale(1.0);
    getSprite().loadTexture("assets/sprites/shadow_lord.png");
}

// phase 2 when below half health
int FinalBoss::getPhase() const{
    if (getHealth() * 2 < getMaxHealth()){
        return 2;
    }
    return 1;
}

// in phase 2 the special comes every 2 turns
int FinalBoss::chooseAction(float distance, int turnNumber) const{
    if (getPhase() == 2 && turnNumber % 2 == 0){
        return ACTION_SPECIAL;
    }
    return MiniBoss::chooseAction(distance, turnNumber);
}

// attack changes as he loses health
string FinalBoss::getSpecialName() const{
    string attacks[3] = {"Shadow Bolt", "Ice Boulder", "Vine Lash"};
    return attacks[getHealth() * 3 / (getMaxHealth() + 1)];
}

string FinalBoss::getTitle() const{
    return "Final Boss";
}
