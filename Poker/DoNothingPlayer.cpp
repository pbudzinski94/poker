#include "DoNothingPlayer.h"

std::vector<int> DoNothingPlayer::getCardToChange(std::vector<Card*> playerCard)
{
    return std::vector<int>();
}

std::string DoNothingPlayer::getName()
{
    return this->name;
}

DoNothingPlayer::DoNothingPlayer(const std::string& name)
    : name(name)
{
}
