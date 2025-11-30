/**
 * @file blackjack.cpp
 * @author Logan Fisher
 * @brief Blackjack card game implementation in C++
 * @version 0.1
 * @date 2025-11-29
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include <algorithm>
#include <chrono>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Card {
    std::string rank;
    std::string suit;
    int value;
};

class Deck {
public:
    Deck() { reset(); }

    void reset() {
        cards.clear();
        static const std::vector<std::string> suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
        static const std::vector<std::string> ranks = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
        static const std::vector<int> values = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

        for (size_t i = 0; i < suits.size(); ++i) {
            for (size_t j = 0; j < ranks.size(); ++j) {
                cards.push_back(Card{ranks[j], suits[i], values[j]});
            }
        }
        shuffle();
    }

    Card deal() {
        if (cards.empty()) {
            reset();
        }
        Card top = cards.back();
        cards.pop_back();
        return top;
    }

private:
    std::vector<Card> cards;

    void shuffle() {
        auto seed = static_cast<unsigned long>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
        std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
    }
};

int handValue(const std::vector<Card>& hand) {
    int total = 0;
    int aces = 0;
    for (const auto& card : hand) {
        total += card.value;
        if (card.rank == "A") {
            ++aces;
        }
    }
    while (total > 21 && aces > 0) {
        total -= 10;  // Convert an Ace from 11 to 1
        --aces;
    }
    return total;
}

void printHand(const std::vector<Card>& hand, bool hideFirst = false) {
    for (size_t i = 0; i < hand.size(); ++i) {
        if (hideFirst && i == 0) {
            std::cout << "[Hidden], ";
        } else {
            std::cout << hand[i].rank << " of " << hand[i].suit << ", ";
        }
    }
}

bool wantsHit() {
    while (true) {
        std::cout << "\nHit or stand? (h/s): ";
        std::string choice;
        if (!std::getline(std::cin, choice)) {
            return false;
        }
        if (!choice.empty()) {
            char c = static_cast<char>(std::tolower(choice[0]));
            if (c == 'h') {
                return true;
            }
            if (c == 's') {
                return false;
            }
        }
        std::cout << "Please enter h to hit or s to stand.\n";
    }
}

bool playAgain() {
    while (true) {
        std::cout << "Play again? (y/n): ";
        std::string choice;
        if (!std::getline(std::cin, choice)) {
            return false;
        }
        if (!choice.empty()) {
            char c = static_cast<char>(std::tolower(choice[0]));
            if (c == 'y') {
                return true;
            }
            if (c == 'n') {
                return false;
            }
        }
        std::cout << "Please enter y or n.\n";
    }
}

void showHands(const std::vector<Card>& player, const std::vector<Card>& dealer, bool hideDealer) {
    std::cout << "Dealer: ";
    printHand(dealer, hideDealer);
    if (!hideDealer) {
        std::cout << "(Total: " << handValue(dealer) << ")";
    }
    std::cout << "\nPlayer: ";
    printHand(player);
    std::cout << "(Total: " << handValue(player) << ")\n";
}

int main() {
    Deck deck;

    std::cout << "=== Blackjack ===\n";
    while (true) {
        std::vector<Card> playerHand;
        std::vector<Card> dealerHand;

        playerHand.push_back(deck.deal());
        dealerHand.push_back(deck.deal());
        playerHand.push_back(deck.deal());
        dealerHand.push_back(deck.deal());

        std::cout << "\n-- New Hand --\n";
        showHands(playerHand, dealerHand, true);

        // Player turn
        while (handValue(playerHand) < 21 && wantsHit()) {
            playerHand.push_back(deck.deal());
            showHands(playerHand, dealerHand, true);
        }

        int playerTotal = handValue(playerHand);
        if (playerTotal > 21) {
            showHands(playerHand, dealerHand, false);
            std::cout << "Player busts. Dealer wins.\n\n";
            if (!playAgain()) {
                break;
            }
            continue;
        }

        // Dealer turn
        std::cout << "\nDealer reveals hand...\n";
        while (handValue(dealerHand) < 17) {
            dealerHand.push_back(deck.deal());
        }
        showHands(playerHand, dealerHand, false);

        int dealerTotal = handValue(dealerHand);
        if (dealerTotal > 21) {
            std::cout << "Dealer busts. You win!\n\n";
        } else if (dealerTotal > playerTotal) {
            std::cout << "Dealer wins.\n\n";
        } else if (dealerTotal < playerTotal) {
            std::cout << "You win!\n\n";
        } else {
            std::cout << "Push.\n\n";
        }

        if (!playAgain()) {
            break;
        }
    }

    std::cout << "Thanks for playing!\n";
    return 0;
}
