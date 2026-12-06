#ifndef BOSSSTATE_HPP
#define BOSSSTATE_HPP

#include <iostream>
#include <string>
#include "GameState.hpp"
#include "Button.hpp"

using namespace std;

class Character;
class MiniBoss;

class BossState : public GameState{
private:
    MiniBoss* boss;
    int phase;
    int turnNumber;
    float bossTimer;
    float attackCooldown;
    float specialCooldown;
    float jumpSpeed;
    bool projectileActive;
    float projectileX;
    string message;
    Button continueButton;
    Button retryButton;
    Button menuButton;

    float getDistance() const;
    int calculateDamage(const Character& attacker, const Character& defender) const;
    void bossAct();
    void endFight(bool heroWon);
    void drawHealthBar(sf::RenderWindow& window, const Character& character, float x, const sf::Color& color) const;
    void drawEnding(sf::RenderWindow& window) const;

public:
    static const int PHASE_FIGHT = 0;
    static const int PHASE_WON = 1;
    static const int PHASE_LOST = 2;

    BossState();
    BossState(Game* game, MiniBoss* boss);
    ~BossState() override;
    BossState(const BossState& other) = delete;
    BossState& operator=(const BossState& other) = delete;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
