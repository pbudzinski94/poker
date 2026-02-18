#include "PokerEngine.h"
#include "CardFace.h"
#include "CardSuit.h"
#include <stdexcept>
#include <algorithm>
#include <random>
#include <iostream>
#include <map>


PokerEngine::PokerEngine(std::vector<Player*> players)
{
	this->players = players;
	this->cards = cards;
	setupInitDeck();
}

void PokerEngine::resetDeck()
{
	this->cards = initDeck;
}

void PokerEngine::setupInitDeck() {
	std::vector<Card*> v;
	for (int i = MIN_FACE; i <= MAX_FACE; i++)
	{
		for (int j = MIN_SUIT; j <= MAX_SUIT; j++)
		{
			v.push_back(new Card((CardSuit)j, (CardFace)i));
		}
	}
	this->initDeck = v;
}


void PokerEngine::shuffleDeck()
{
	this->cards = this->initDeck;
	std::random_device rd;
	std::mt19937 rng(rd());
	std::shuffle(this->cards.begin(), this->cards.end(), rng);
}

std::vector<PokerResultDescription> PokerEngine::calculateResults()
{
	std::vector<PokerResultDescription> v;
	v.reserve(this->playerHands.size());

	for (auto& hand : this->playerHands)
	{
		v.push_back(this->calculateResult(hand));
	}
	return v;
}

PokerResultDescription PokerEngine::calculateResult(std::vector<Card*> cards)
{
	if (cards.size() != 5) {
		throw std::invalid_argument("Cannot have different number of cards then 5");
	}
	std::sort(cards.begin(), cards.end(),
		[](Card* a, Card* b) {
			return a->getFace() < b->getFace();
		});

	bool isStraight = true;
	int lastFace = -1;
	for (auto& i : cards)
	{
		if (lastFace == -1) {
			lastFace = static_cast<int> (i->getFace());
		}
		else if (lastFace != (static_cast<int> (i->getFace()) - 1)) {
			isStraight = false;
			break;
		}
		else {
			lastFace = static_cast<int> (i->getFace());
		}
	}

	CardSuit firstSuit = cards.at(0)->getSuit();
	bool isFlush = std::all_of(cards.begin(), cards.end(),
		[firstSuit](Card* a) {
			return a->getSuit() == firstSuit;
		});
	if (isFlush && isStraight) {
		if (cards.at(0)->getFace() == CardFace::TEN) {
			return PokerResultDescription(PokerHand::RoyalFlush, CardFace::ACE, CardFace::KING);
		}
		else {
			return PokerResultDescription(PokerHand::StraightFlush, cards.at(4)->getFace(), cards.at(3)->getFace());
		}
	}
	else if (isFlush) {
		return PokerResultDescription(PokerHand::Flush, cards.at(4)->getFace(), cards.at(3)->getFace());
	}
	else if (isStraight) {
		return PokerResultDescription(PokerHand::Straight, cards.at(4)->getFace(), cards.at(3)->getFace());
	}
	std::map<CardFace, int> cardMap;
	for (auto& card : cards)
	{
		if (cardMap.contains(card->getFace())) {
			cardMap[card->getFace()] += 1;
		}
		else {
			cardMap.insert({ card->getFace(), 1});
		}
	}

	std::vector<std::pair<CardFace, int>> cardPower(cardMap.begin(), cardMap.end());

	std::sort(cardPower.begin(), cardPower.end(),
		[](auto const& lhs, auto const& rhs) {
			if (lhs.second != rhs.second) return lhs.second > rhs.second;
			return lhs.first > rhs.first;
		});

	if (cardPower[0].second == 4) {
		return PokerResultDescription(PokerHand::FourOfAKind, cardPower[0].first, cardPower[1].first);
	}
	else if (cardPower[0].second == 3) {
		if (cardPower[1].second == 2) {
			return PokerResultDescription(PokerHand::FullHouse, cardPower[0].first, cardPower[1].first);
		}
		else {
			return PokerResultDescription(PokerHand::ThreeOfAKind, cardPower[0].first, cardPower[1].first);
		}
	}
	else if (cardPower[0].second == 2) {
		if (cardPower[1].second == 2) {
			return PokerResultDescription(PokerHand::TwoPair, cardPower[0].first, cardPower[1].first);
		}
		else {
			return PokerResultDescription(PokerHand::OnePair, cardPower[0].first, cardPower[1].first);
		}
	}
	else {
		return PokerResultDescription(PokerHand::HighCard, cardPower[0].first, cardPower[1].first);
	}
}

PokerResultDescription PokerEngine::result(std::vector<Card*>)
{
	PokerHand hand;
	CardFace primaryFace;
	CardFace secondaryFace;

	return PokerResultDescription(hand, primaryFace, secondaryFace);
}

void PokerEngine::play()
{
	this->shuffleDeck();

	this->playerHands.clear();
	this->playerHands.resize(this->players.size());

	for (size_t i = 0; i < this->players.size(); i++)
	{
		this->playerHands[i] = this->pop(5);
	}

	for (int i = 0; i < this->players.size(); i++)
	{
		std::vector<int> toExchange = players.at(i)->getCardToChange(this->playerHands.at(i));
		std::cout << "Gracz " << this->players.at(i)->getName() << " wymienia " << toExchange.size() << " karty" << std::endl;

		std::sort(toExchange.rbegin(), toExchange.rend());

		for (auto& index : toExchange)
		{
			this->playerHands.at(i).erase(this->playerHands.at(i).begin() + index);
			this->playerHands.at(i).push_back(this->pop(1).at(0));
		}
	}

	printHands();

	std::vector<PokerResultDescription> results = calculateResults();
	std::map<std::string, PokerResultDescription> m;

	for (size_t i = 0; i < results.size(); ++i) {
		m.emplace(this->players[i]->getName(), results[i]);
	}

	std::vector<std::pair<std::string, PokerResultDescription>> resultTable(m.begin(), m.end());

	std::sort(resultTable.begin(), resultTable.end(),
		[](std::pair<std::string, PokerResultDescription> const& lhs, std::pair<std::string, PokerResultDescription> const& rhs) {
			return lhs.second.calculatePoints() > rhs.second.calculatePoints();
		});
	std::cout << "Ranging: ";
	for (size_t i = 0; i < resultTable.size(); i++)
	{
		std::cout << i <<". " << resultTable[i].first << ": " << resultTable[i].second.getTextSummary();

	}
}

void PokerEngine::printHands() {
	for (size_t i = 0; i < players.size(); i++)
	{
		std::cout << players.at(i)->getName() << ": ";
		for (size_t j = 0; j < playerHands.at(i).size(); j++)
		{
			playerHands.at(i).at(j)->print();
			std::cout << ", ";
		}
		std::cout << std::endl;
	}
}

std::vector<Card*> PokerEngine::pop(int number)
{
	if (number <= 0) {
		throw std::invalid_argument("number must be > 0");
	}
	if (static_cast<size_t>(number) > this->cards.size()) {
		throw std::out_of_range("Not enough elements");
	}

	std::vector<Card*> result(
		this->cards.end() - number,
		this->cards.end()
	);

	this->cards.erase(this->cards.end() - number, this->cards.end());
	return result;
}
