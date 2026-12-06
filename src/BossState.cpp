#include <iostream>
#include <cmath>
#include "BossState.hpp"
#include "Game.hpp"
#include "Hero.hpp"
#include "MiniBoss.hpp"
#include "CombatAction.hpp"
#include "SoundManager.hpp"

using namespace std;

BossState::BossState()
    : GameState(), boss(new MiniBoss()), phase(PHASE_FIGHT), turnNumber(0), bossTimer(1.5f), attackCooldown(0.0f), specialCooldown(0.0f),
      jumpSpeed(0.0f), projectileActive(false), projectileX(0.0f), message(""), continueButton(), retryButton(), menuButton(){
}

BossState::BossState(Game* game, MiniBoss* boss)
    : GameState(game), boss(boss), phase(PHASE_FIGHT), turnNumber(0), bossTimer(1.5f), attackCooldown(0.0f), specialCooldown(0.0f),
      jumpSpeed(0.0f), projectileActive(false), projectileX(0.0f), message(boss->getName() + " blocks your path!"),
      continueButton("Continue", game->getFont(), 380.0f, 450.0f, 200.0f, 45.0f),
      retryButton("Retry Chapter", game->getFont(), 380.0f, 330.0f, 200.0f, 45.0f),
      menuButton("Main Menu", game->getFont(), 380.0f, 390.0f, 200.0f, 45.0f){
    continueButton.setColor(sf::Color(190, 140, 40));
    retryButton.setColor(sf::Color(190, 140, 40));
    if (game->getChapter() == Game::FINAL_CHAPTER){ // last chapter so go back to menu after winning
        continueButton.setText("Main Menu");
    }
}

BossState::~BossState(){
    delete boss;
}

float BossState::getDistance() const{
    return fabs(boss->getCenterX() - game->getHero()->getCenterX());
}

// damage = 2 * strength - defence / 2
int BossState::calculateDamage(const Character& attacker, const Character& defender) const{
    int damage = attacker.getTotalStats().getStrength() * 2 - defender.getTotalStats().getDefence() / 2;
    if (damage < 1){
        damage = 1;
    }
    return damage;
}

// boss picks an action every 2 seconds using chooseAction
void BossState::bossAct(){
    Hero* hero = game->getHero();
    turnNumber += 1;
    int action = boss->chooseAction(getDistance(), turnNumber);
    if (action == ACTION_SPECIAL && !projectileActive){
        projectileActive = true;
        projectileX = boss->getCenterX() - 50.0f;
        message = boss->getName() + " uses " + boss->getSpecialName() + "! Jump!";
    }
    else if (action == ACTION_REST){
        boss->heal(15);
        message = boss->getName() + " stops to rest and heals.";
    }
    else if (action == ACTION_QUICK_ATTACK || action == ACTION_POWER_ATTACK){
        float multiplier = 1.0f;
        if (action == ACTION_POWER_ATTACK){
            multiplier = 1.5f;
        }
        hero->takeDamage(calculateDamage(*boss, *hero), multiplier);
        boss->getSprite().playAttack();
        message = boss->getName() + " hits you! Back away or strike back.";
    }
}

void BossState::endFight(bool heroWon){
    Hero* hero = game->getHero();
    projectileActive = false;
    if (!heroWon){
        phase = PHASE_LOST;
        return;
    }
    phase = PHASE_WON;
    hero->addShard();
    hero->addGold(boss->getRewardGold());
    hero->addScore(hero->getHealth() * 3);
    SoundManager::getInstance().playClick();
}

// W jump, Space attack, Q special. moving is done in update()
void BossState::handleInput(const sf::Event& event){
    if (phase == PHASE_WON){
        if (continueButton.isClicked(event)){
            if (game->getChapter() == Game::FINAL_CHAPTER){
                game->showMenu();
            }
            else{
                game->finishChapter();
            }
        }
        return;
    }
    if (phase == PHASE_LOST){
        if (retryButton.isClicked(event)){
            game->startChapter();
        }
        else if (menuButton.isClicked(event)){
            game->showMenu();
        }
        return;
    }
    if (event.type != sf::Event::KeyPressed){
        return;
    }
    Hero* hero = game->getHero();
    sf::Keyboard::Key key = event.key.code;
    if ((key == sf::Keyboard::W || key == sf::Keyboard::Up) && hero->getHeightAboveGround() == 0.0f){
        jumpSpeed = 520.0f;
    }
    else if ((key == sf::Keyboard::Space || key == sf::Keyboard::Enter) && attackCooldown <= 0.0f){
        attackCooldown = 0.4f;
        hero->getSprite().playAttack();
        SoundManager::getInstance().playClick();
        if (getDistance() <= Enemy::MELEE_RANGE){
            int damage = calculateDamage(*hero, *boss);
            boss->takeDamage(damage);
            message = "You hit " + boss->getName() + " for " + to_string(damage) + " damage.";
        }
        else{
            message = "Too far away! Get closer to attack.";
        }
    }
    else if (key == sf::Keyboard::Q && specialCooldown <= 0.0f){
        if (getDistance() > hero->getSpecialRange()){
            message = "Too far away for " + hero->getSpecialName() + "!";
        }
        else{
            specialCooldown = 4.0f;
            hero->getSprite().playAttack();
            message = hero->getSpecialName() + " deals " + to_string(hero->useSpecial(*boss)) + " damage!";
        }
    }
}

void BossState::update(float dt){
    Hero* hero = game->getHero();
    hero->update(dt);
    boss->update(dt);

    // jump and gravity
    hero->setHeightAboveGround(hero->getHeightAboveGround() + jumpSpeed * dt);
    jumpSpeed -= 1400.0f * dt;
    if (hero->getHeightAboveGround() <= 0.0f){
        hero->setHeightAboveGround(0.0f);
        jumpSpeed = 0.0f;
    }
    if (phase != PHASE_FIGHT){
        return;
    }

    // move the hero, can't walk past the boss
    float speed = 220.0f * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)){
        hero->moveBy(-speed);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)){
        hero->moveBy(speed);
    }
    if (hero->getPositionX() < 20.0f){
        hero->setPositionX(20.0f);
    }
    if (hero->getPositionX() > boss->getPositionX() - 70.0f){
        hero->setPositionX(boss->getPositionX() - 70.0f);
    }

    // boss walks towards the hero
    if (getDistance() > Enemy::MELEE_RANGE - 30.0f){
        boss->moveBy(-70.0f * dt);
    }
    if (boss->getPositionX() > 860.0f){
        boss->setPositionX(860.0f);
    }

    attackCooldown -= dt;
    specialCooldown -= dt;
    bossTimer -= dt;
    if (bossTimer <= 0.0f){
        bossAct();
        bossTimer = 2.0f;
    }

    // projectile goes left, hero has to jump over it
    if (projectileActive){
        projectileX -= 330.0f * dt;
        if (fabs(projectileX - hero->getCenterX()) < 30.0f && hero->getHeightAboveGround() < 50.0f){
            hero->takeDamage(boss->getSpecialDamage());
            projectileActive = false;
        }
        else if (projectileX < 0.0f){
            projectileActive = false;
        }
    }

    if (!boss->isAlive()){
        endFight(true);
    }
    else if (!hero->isAlive()){
        endFight(false);
    }
}

void BossState::drawHealthBar(sf::RenderWindow& window, const Character& character, float x, const sf::Color& color) const{
    drawText(window, character.getName() + "   " + to_string(character.getHealth()) + " / " + to_string(character.getMaxHealth()), 16, x, 15.0f);
    sf::RectangleShape back(sf::Vector2f(300.0f, 16.0f));
    back.setPosition(x, 42.0f);
    back.setFillColor(sf::Color(40, 40, 55));
    back.setOutlineColor(sf::Color::White);
    back.setOutlineThickness(1.0f);
    window.draw(back);
    sf::RectangleShape bar(sf::Vector2f(300.0f * character.getHealth() / character.getMaxHealth(), 16.0f));
    bar.setPosition(x, 42.0f);
    bar.setFillColor(color);
    window.draw(bar);
}

// ending screen after the shadow lord is beaten
void BossState::drawEnding(sf::RenderWindow& window) const{
    const Hero* hero = game->getHero();
    sf::RectangleShape background(sf::Vector2f((float)WINDOW_WIDTH, (float)WINDOW_HEIGHT));
    background.setFillColor(sf::Color(40, 40, 90));
    window.draw(background);
    drawCenteredText(window, "The Crystal of Light is restored!", 36, 70.0f, sf::Color(240, 200, 80));
    sf::Color shardColors[3] = {sf::Color(70, 180, 100), sf::Color(130, 220, 240), sf::Color(160, 90, 210)};
    for (int i = 0; i < 3; i += 1){
        sf::CircleShape shard(30.0f, 4); // 4 points makes a diamond
        shard.setScale(0.7f, 1.2f);
        shard.setPosition(349.0f + i * 110.0f, 160.0f);
        shard.setFillColor(shardColors[i]);
        window.draw(shard);
    }
    drawCenteredText(window, "3 / 3 crystal shards", 20, 255.0f, sf::Color::White);
    // 50 extra points for every item
    int finalScore = hero->getScore() + hero->getInventory().getSize() * 50;
    drawPanel(window, 280.0f, 310.0f, 400.0f, 210.0f);
    drawCenteredText(window, "Final Score: " + to_string(finalScore), 30, 335.0f, sf::Color(240, 200, 80));
    drawCenteredText(window, "Minigames + boss health left + items", 16, 390.0f, sf::Color(200, 200, 200));
    continueButton.draw(window);
}

void BossState::draw(sf::RenderWindow& window) const{
    const Hero* hero = game->getHero();
    if (phase == PHASE_WON && game->getChapter() == Game::FINAL_CHAPTER){
        drawEnding(window);
        return;
    }
    if (phase == PHASE_LOST){
        // game over screen
        sf::RectangleShape background(sf::Vector2f((float)WINDOW_WIDTH, (float)WINDOW_HEIGHT));
        background.setFillColor(sf::Color::Black);
        window.draw(background);
        drawCenteredText(window, "GAME OVER", 56, 170.0f, sf::Color(220, 60, 60));
        drawCenteredText(window, "Your hero has fallen.", 20, 250.0f, sf::Color::White);
        retryButton.draw(window);
        menuButton.draw(window);
        return;
    }

    sf::RectangleShape ground(sf::Vector2f((float)WINDOW_WIDTH, WINDOW_HEIGHT - Character::GROUND_Y));
    ground.setPosition(0.0f, Character::GROUND_Y);
    ground.setFillColor(sf::Color(70, 80, 105));
    window.draw(ground);
    drawHealthBar(window, *hero, 40.0f, sf::Color(80, 190, 90));
    drawHealthBar(window, *boss, 620.0f, sf::Color(210, 70, 60));
    hero->draw(window, game->getFont());
    boss->draw(window, game->getFont());
    if (projectileActive){
        sf::CircleShape projectile(14.0f, 4);
        projectile.setOrigin(14.0f, 14.0f);
        projectile.setPosition(projectileX, Character::GROUND_Y - 25.0f);
        projectile.setFillColor(boss->getColor());
        projectile.setOutlineColor(sf::Color::White);
        projectile.setOutlineThickness(2.0f);
        window.draw(projectile);
    }
    drawCenteredText(window, message, 18, 85.0f, sf::Color(240, 200, 80));
    string special = hero->getSpecialName() + " (ready)";
    if (specialCooldown > 0.0f){
        special = hero->getSpecialName() + " (" + to_string((int)specialCooldown + 1) + "s)";
    }
    drawCenteredText(window, "A/D move    W jump    Space attack    Q " + special, 16, 550.0f, sf::Color(200, 200, 200));

    if (phase == PHASE_WON){
        drawPanel(window, 230.0f, 170.0f, 500.0f, 350.0f);
        drawCenteredText(window, "Victory!", 40, 195.0f, sf::Color(130, 220, 130));
        drawCenteredText(window, "You won crystal shard " + to_string(hero->getShards()) + " / 3", 22, 270.0f, sf::Color::White);
        drawCenteredText(window, "+" + to_string(boss->getRewardGold()) + " gold      Score: " + to_string(hero->getScore()), 18, 320.0f, sf::Color(240, 200, 80));
        continueButton.draw(window);
    }
}
