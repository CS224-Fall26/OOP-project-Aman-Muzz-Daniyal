#include <iostream>
#include "MinigameFactory.hpp"
#include "DevilsDeep.hpp"
#include "Knightrunners.hpp"
#include "Alchemist.hpp"

using namespace std;

MinigameFactory::MinigameFactory() : extraCoinsPerChapter(4){
}

MinigameFactory::MinigameFactory(int extraCoinsPerChapter) : extraCoinsPerChapter(extraCoinsPerChapter){
}

int MinigameFactory::getExtraCoinsPerChapter() const{
    return extraCoinsPerChapter;
}

/*
StoryState finishes the chapter story and calls Game::startMinigame()
Game asks this factory to create a minigame for the current chapter
Calculate coinsNeeded as 8 + (chapter - 1) * extraCoinsPerChapter
Chapter 1: Devil's Deep, chapter 2: Knightrunners, chapter 3: Alchemist
Return the object through a Minigame pointer
Game passes that pointer to the new MinigameState
*/
Minigame* MinigameFactory::create(int chapter) const{
    int coinsNeeded = 8 + (chapter - 1) * extraCoinsPerChapter;
    if (chapter == 2){
        return new Knightrunners(20.0f, 85.0f);
    }
    if (chapter == 3){
        return new Alchemist(30.0f, coinsNeeded);
    }
    return new DevilsDeep(30.0f, coinsNeeded, 4 + chapter);
}
