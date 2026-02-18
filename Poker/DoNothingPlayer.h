#pragma once
#include "Player.h"

class DoNothingPlayer : public Player
{
private:
	std::string name;

public:
	std::vector<int> getCardToChange(std::vector<Card*> playerCard) override;
	std::string getName() override;
	DoNothingPlayer(const std::string& name);
};

