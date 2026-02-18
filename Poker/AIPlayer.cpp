#include "AIPlayer.h"
#include <map>
#include <algorithm>

static int faceValue(Card* c) {
    return static_cast<int>(c->getFace());
}

AIPlayer::AIPlayer(const std::string& name) : name(name) {}

std::string AIPlayer::getName() {
    return name;
}

std::vector<int> AIPlayer::getCardToChange(std::vector<Card*> hand)
{
    if (hand.size() != 5) {
        std::vector<int> all;
        for (int i = 0; i < static_cast<int>(hand.size()); ++i) all.push_back(i);
        return all;
    }

    std::map<int, std::vector<int>> faceToIdx;
    for (int i = 0; i < 5; ++i) {
        faceToIdx[faceValue(hand[i])].push_back(i);
    }

    std::vector<std::vector<int>> groups;
    for (auto& [f, idxs] : faceToIdx) {
        if (idxs.size() >= 2) groups.push_back(idxs);
    }

    std::sort(groups.begin(), groups.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) {
            return a.size() > b.size();
        });

    if (!groups.empty()) {
        std::vector<bool> keep(5, false);
        for (auto& g : groups) {
            for (int idx : g) keep[idx] = true;
        }

        std::vector<int> toChange;
        for (int i = 0; i < 5; ++i) {
            if (!keep[i]) toChange.push_back(i);
        }
        return toChange;
    }

    {
        std::map<int, std::vector<int>> suitToIdx;
        for (int i = 0; i < 5; ++i) {
            int s = static_cast<int>(hand[i]->getSuit());
            suitToIdx[s].push_back(i);
        }

        for (auto& [s, idxs] : suitToIdx) {
            if (idxs.size() == 4) {
                std::vector<bool> keep(5, false);
                for (int idx : idxs) keep[idx] = true;

                std::vector<int> toChange;
                for (int i = 0; i < 5; ++i) if (!keep[i]) toChange.push_back(i);
                return toChange;
            }
        }
    }

    struct Item { int val; int idx; };
    std::vector<Item> items;
    items.reserve(5);
    for (int i = 0; i < 5; ++i) items.push_back({ faceValue(hand[i]), i });

    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.val < b.val;
        });

    int bestLen = 1, bestEnd = 0;
    int curLen = 1;

    for (int i = 1; i < 5; ++i) {
        if (items[i].val == items[i - 1].val + 1) {
            curLen++;
        }
        else {
            curLen = 1;
        }

        if (curLen > bestLen) {
            bestLen = curLen;
            bestEnd = i;
        }
    }

    if (bestLen >= 4) {
        std::vector<bool> keep(5, false);
        int start = bestEnd - bestLen + 1;
        for (int i = start; i <= bestEnd; ++i) {
            keep[items[i].idx] = true;
        }

        std::vector<int> toChange;
        for (int i = 0; i < 5; ++i) if (!keep[i]) toChange.push_back(i);
        return toChange;
    }

    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.val > b.val;
        });

    std::vector<bool> keep(5, false);
    keep[items[0].idx] = true;
    keep[items[1].idx] = true;

    std::vector<int> toChange;
    for (int i = 0; i < 5; ++i) if (!keep[i]) toChange.push_back(i);
    return toChange;
}