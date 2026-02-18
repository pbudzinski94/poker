#pragma once
#include "Player.h"
class HumanPlayer :
    public Player
{
private:
    std::string name;

public:
    HumanPlayer(std::string name);
    std::vector<int> getCardToChange(std::vector<Card*> playerCard) override;
    std::string getName() override;
};

