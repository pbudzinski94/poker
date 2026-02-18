#pragma once
#include <vector>
#include "Card.h"
#include <string>

class Player
{
public:
	virtual std::vector<int> getCardToChange(std::vector<Card*> playerCard) = 0;
	virtual std::string getName() = 0;
	virtual ~Player() = default;
};

