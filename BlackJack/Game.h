#pragma once
#include "Deck.h"
#include "Hand.h"

class Game {
public:
    Game();
    void run();

private:
    enum class State {
        Betting,
        PlayerTurn,
        DealerTurn,
        RoundEnd,
        Exit
    };

    void processInput();
    void update();
    void render();

    void startRound();
    void resolveRound();

    Deck deck;
    Hand playerHand;
    Hand dealerHand;

    int playerMoney;
    int currentBet;
    State state;
    bool running;

    char input;
};
