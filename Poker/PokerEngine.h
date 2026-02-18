#pragma once
#include <vector>
#include "Player.h"
#include "PokerResultDescription.h"

class PokerEngine
{
	std::vector<Player*> players;
	std::vector<Card*> cards;
	std::vector<Card*> initDeck;
	std::vector<std::vector<Card*>> playerHands;
	void resetDeck();
	void setupInitDeck();
	void shuffleDeck();
	std::vector<PokerResultDescription> calculateResults();
	PokerResultDescription calculateResult(std::vector<Card*> cards);
	PokerResultDescription result(std::vector<Card*>);
	void printHands();

public:
	PokerEngine(std::vector<Player*> players);
	void play();
	std::vector<Card*> pop(int number);
};

