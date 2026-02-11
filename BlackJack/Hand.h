#pragma once
#include <vector>
#include "Card.h"

class Hand {
public:
    void addCard(const Card& card);
    void clear();
    int getScore() const;
    bool isBlackjack() const;
    void print(bool hideFirst = false) const;

private:
    std::vector<Card> cards;
};
