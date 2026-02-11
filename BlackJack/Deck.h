#pragma once
#include <vector>
#include "Card.h"

class Deck {
public:
    Deck();
    Card draw();
    void reset();

private:
    std::vector<Card> cards;
    void shuffle();
};
