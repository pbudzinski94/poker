#include "PokerResultDescription.h"

float PokerResultDescription::calculatePoints() const
{
	if (pokerHand != PokerHand::RoyalFlush) {
		float handPoints = static_cast<float> (pokerHand);
		float primaryFacePoints = static_cast<float>(primaryFace) / 100;
		float secondaryFacePoints = static_cast<float>(secondaryFace) / 10000;
		return handPoints + primaryFacePoints + secondaryFacePoints;
	} else if(pokerHand == PokerHand::RoyalFlush){
		return static_cast<float> (pokerHand);
	}
	return 0.0f;
}

std::string PokerResultDescription::getTextSummary() const
{
    switch (pokerHand)
    {
    case PokerHand::HighCard:        return "High Card";
    case PokerHand::OnePair:         return "One Pair";
    case PokerHand::TwoPair:         return "Two Pair";
    case PokerHand::ThreeOfAKind:    return "Three of a Kind";
    case PokerHand::Straight:        return "Straight";
    case PokerHand::Flush:           return "Flush";
    case PokerHand::FullHouse:       return "Full House";
    case PokerHand::FourOfAKind:     return "Four of a Kind";
    case PokerHand::StraightFlush:   return "Straight Flush";
    case PokerHand::RoyalFlush:      return "Royal Flush";
    }

    return "Unknown";
}


PokerResultDescription::PokerResultDescription(const PokerHand& pokerHand, const CardFace& primaryFace, const CardFace& secondaryFace)
	: pokerHand(pokerHand), primaryFace(primaryFace), secondaryFace(secondaryFace) {}
