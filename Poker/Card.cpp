#include "Card.h"
#include <iostream>
#include <string>

Card::Card(CardSuit suit, CardFace face) : suit(suit), face(face) {}

CardFace Card::getFace() const {
	return face;
}

CardSuit Card::getSuit() const {
	return suit;
}

void Card::print() const
{
	std::string value;
	if (getFace() <= CardFace::TEN) {
		value = std::to_string(static_cast<int>(getFace()));
	} else if(getFace() == CardFace::JACK) {
		value = "J";
	}
	else if (getFace() == CardFace::QUEEN) {
		value = "Q";
	}
	else if (getFace() == CardFace::KING) {
		value = "K";
	}
	else if (getFace() == CardFace::ACE) {
		value = "A";
	}
	std::string faceString;

	if (getSuit() == CardSuit::HEARTS) {
		faceString = "<3";
	} else if (getSuit() == CardSuit::DIAMONDS) {
		faceString = "<>";
	} else if (getSuit() == CardSuit::SPADES) {
		faceString = "^";
	} else {
		faceString = "&";
	}
	std::cout << value + faceString;
}
