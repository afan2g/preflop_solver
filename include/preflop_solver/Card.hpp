#ifndef CARD_H
#define CARD_H

#include <string>

class Card {
   public:
    enum class Suit { Spades, Hearts, Diamonds, Clubs };

    enum class Rank {
        Two = 2,
        Three,
        Four,
        Five,
        Six,
        Seven,
        Eight,
        Nine,
        Ten,
        Jack = 11,
        Queen,
        King,
        Ace
    };
    Card(Suit suit, Rank rank) : suit(suit), rank(rank) {};

    Suit getSuit() const { return suit; };
    Rank getRank() const { return rank; };
    std::string to_string() const;
    bool operator<(const Card& other) const { return rank < other.rank; };
    bool operator>(const Card& other) const { return rank > other.rank; };
    bool operator==(const Card& other) const { return rank == other.rank; };

   private:
    Suit suit;
    Rank rank;
};

#endif
