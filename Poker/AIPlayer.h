#pragma once
#include "Player.h"

class AIPlayer :
    public Player
{
private:
    std::string name;

public:
    explicit AIPlayer(const std::string& name);

    std::vector<int> getCardToChange(std::vector<Card*> playerCard) override;
    std::string getName() override;
};

