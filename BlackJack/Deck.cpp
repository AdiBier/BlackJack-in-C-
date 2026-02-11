#include "Deck.h"
#include <algorithm>
#include <random>

Deck::Deck() {
    reset();
}

void Deck::reset() {
    cards.clear();

    for (int i = 2; i <= 10; ++i)
        for (int j = 0; j < 4; ++j)
            cards.push_back({ i });

    for (int j = 0; j < 4 * 3; ++j)
        cards.push_back({ 10 });

    for (int j = 0; j < 4; ++j)
        cards.push_back({ 11 });

    shuffle();
}

Card Deck::draw() {
    if (cards.empty())
        reset();

    Card c = cards.back();
    cards.pop_back();
    return c;
}

void Deck::shuffle() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::shuffle(cards.begin(), cards.end(), gen);
}
