#include "Game.h"
#include <iostream>

Game::Game()
    : playerMoney(1000), currentBet(0), state(State::Betting), running(true) {
}

void Game::run() {
    while (running) {
        processInput();
        update();
        render();
    }
}

void Game::processInput() {
    if (state == State::Betting) {
        std::cout << "Choose bet (50/100): ";
        std::cin >> currentBet;
    }
    else if (state == State::PlayerTurn) {
        std::cout << "Hit or Stand (h/s): ";
        std::cin >> input;
    }
    else if (state == State::RoundEnd) {
        std::cout << "Play again? (y/n): ";
        std::cin >> input;
    }
}

void Game::update() {
    switch (state) {
    case State::Betting:
        if ((currentBet == 50 || currentBet == 100) && currentBet <= playerMoney) {
            startRound();
            state = State::PlayerTurn;
        }
        break;

    case State::PlayerTurn:
        if (input == 'h') {
            playerHand.addCard(deck.draw());
            if (playerHand.getScore() > 21)
                state = State::RoundEnd;
        }
        else if (input == 's') {
            state = State::DealerTurn;
        }
        break;

    case State::DealerTurn:
        while (dealerHand.getScore() < 17)
            dealerHand.addCard(deck.draw());
        state = State::RoundEnd;
        break;

    case State::RoundEnd:
        resolveRound();
        if (input == 'n' || playerMoney <= 0) {
            running = false;
            state = State::Exit;
        }
        else {
            state = State::Betting;
        }
        break;

    case State::Exit:
        running = false;
        break;
    }
}

void Game::render() {
    if (state == State::Betting) {
        std::cout << "\nMoney: $" << playerMoney << "\n";
    }
    else if (state == State::PlayerTurn) {
        std::cout << "\nDealer: ";
        dealerHand.print(true);
        std::cout << "Player: ";
        playerHand.print();
        std::cout << "Score: " << playerHand.getScore() << "\n";
    }
    else if (state == State::DealerTurn) {
        std::cout << "\nDealer turn...\n";
    }
    else if (state == State::RoundEnd) {
        std::cout << "\nDealer: ";
        dealerHand.print();
        std::cout << "Dealer score: " << dealerHand.getScore() << "\n";

        std::cout << "Player score: " << playerHand.getScore() << "\n";
        std::cout << "Money: $" << playerMoney << "\n";
    }
}

void Game::startRound() {
    playerHand.clear();
    dealerHand.clear();

    playerHand.addCard(deck.draw());
    playerHand.addCard(deck.draw());
    dealerHand.addCard(deck.draw());
    dealerHand.addCard(deck.draw());
}

void Game::resolveRound() {
    int playerScore = playerHand.getScore();
    int dealerScore = dealerHand.getScore();

    if (playerHand.isBlackjack()) {
        int win = static_cast<int>(currentBet * 1.5);
        playerMoney += win;
        std::cout << "Blackjack! You win $" << win << "\n";
    }
    else if (playerScore > 21) {
        playerMoney -= currentBet;
        std::cout << "You busted.\n";
    }
    else if (dealerScore > 21 || playerScore > dealerScore) {
        playerMoney += currentBet;
        std::cout << "You win.\n";
    }
    else if (playerScore < dealerScore) {
        playerMoney -= currentBet;
        std::cout << "You lose.\n";
    }
    else {
        std::cout << "Draw.\n";
    }
}
