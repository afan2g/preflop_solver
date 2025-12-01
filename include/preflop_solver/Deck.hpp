#ifndef DECK_H
#define DECK_H

#include <random>
#include <vector>

#include "Card.hpp"
class Deck {
   private:
    std::vector<Card> deck;
    std::mt19937 rng;

   public:
    Deck();
    void shuffle();
    Card dealCard();
    void burnCard();
    void reset();
    const std::vector<Card> getDeck() const { return deck; }
};

#endif