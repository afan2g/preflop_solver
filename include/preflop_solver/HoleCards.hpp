#ifndef HOLECARDS_H
#define HOLECARDS_H

#include <array>

#include "Card.hpp"

class HoleCards {
   private:
    std::array<Card, 2> cards;

   public:
    HoleCards(const Card& card1, const Card& card2) : cards{card1, card2} {}

    const Card& operator[](std::size_t i) const { return cards[i]; };
    const std::array<Card, 2>& getCards() const { return cards; };
};

#endif