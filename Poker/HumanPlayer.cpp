#include "HumanPlayer.h"
#include <iostream>
#include <sstream>

HumanPlayer::HumanPlayer(std::string name) : name(name)
{
}

std::vector<int> HumanPlayer::getCardToChange(std::vector<Card*> playerCard)
{
    std::vector<int> values;
    std::string input;

    std::cout << "Twoje karty to: " << std::endl;
    for (int i = 0; i < playerCard.size(); i++)
    {
        std::cout << i << ": ";
        playerCard.at(i)->print();
        std::cout << ", ";
    }
    std::cout << std::endl;
    std::cout << "Podaj karty do wymiany (liczby oddzielone przecinkami): ";
    std::getline(std::cin >> std::ws, input);

    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ',')) {
        token.erase(0, token.find_first_not_of(" \t"));
        if (token.empty()) continue;
        token.erase(token.find_last_not_of(" \t") + 1);
        if (token.empty()) continue;

        try {
            int value = std::stoi(token);
            if (value >= 0 && value < 5) {
                values.push_back(value);
            }
        }
        catch (...) {
            // do nothing
        }
    }

    return values;
}

std::string HumanPlayer::getName()
{
    return name;
}
