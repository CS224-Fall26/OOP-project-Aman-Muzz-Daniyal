#ifndef FINALBOSS_HPP
#define FINALBOSS_HPP
#include <iostream>
#include "MiniBoss.hpp"
using namespace std;

// shadow lord, the last boss
class FinalBoss : public MiniBoss{
public:
    FinalBoss();
    FinalBoss(const string& name);
    int getPhase() const;
    int chooseAction(float distance, int turnNumber) const override;
    string getSpecialName() const override;
    string getTitle() const override;
};

#endif
