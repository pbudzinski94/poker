#pragma once
#include "CardFace.h"
#include "CardSuit.h"
#include <string>

enum class PokerHand {
	HighCard,
	OnePair,
	TwoPair,
	ThreeOfAKind,
	Straight,
	Flush,
	FullHouse,
	FourOfAKind,
	StraightFlush,
	RoyalFlush
};

class PokerResultDescription {
	PokerHand pokerHand = PokerHand::HighCard;
	CardFace primaryFace = CardFace::TWO;
	CardFace secondaryFace = CardFace::TWO;
public:
	float calculatePoints() const;
	std::string getTextSummary() const;

	PokerResultDescription() = default;

	PokerResultDescription(const PokerHand& pokerHand, const CardFace& primaryFace, const CardFace& secondaryFace);
};