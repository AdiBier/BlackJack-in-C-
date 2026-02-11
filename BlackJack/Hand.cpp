#include "Hand.h"
#include <iostream>

void Hand::addCard(const Card& card) {
    cards.push_back(card);
}

void Hand::clear() {
    cards.clear();
}

int Hand::getScore() const {
    int total = 0;
    int aces = 0;

    for (const auto& c : cards) {
        total += c.value;
        if (c.value == 11)
            aces++;
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    return total;
}

bool Hand::isBlackjack() const {
    return cards.size() == 2 && getScore() == 21;
}

void Hand::print(bool hideFirst) const {
    for (size_t i = 0; i < cards.size(); ++i) {
        if (i == 0 && hideFirst)
            std::cout << "[Hidden] ";
        else
            std::cout << cards[i].value << " ";
    }
    std::cout << "\n";
}
