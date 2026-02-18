#include <iostream>
#include "PokerEngine.h"
#include "DoNothingPlayer.h"
#include "HumanPlayer.h"
#include "AIPlayer.h"

int main()
{
    DoNothingPlayer alice("Alice");
    AIPlayer bob("Bob");

    std::cout << "Podaj imie: ";
    std::string name;
    std::cin >> name;
    HumanPlayer you(name);

    PokerEngine pokerEngine({ &alice, &bob, &you });
    pokerEngine.play();
}