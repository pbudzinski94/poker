#pragma once
#include "CardSuit.h"
#include "CardFace.h"
class Card
{
private:
	CardSuit suit;
	CardFace face;

public:
	Card(CardSuit suit, CardFace face);
	
	CardFace getFace() const;

	CardSuit getSuit() const;

	void print() const;
};

