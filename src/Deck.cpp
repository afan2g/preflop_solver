#include "Deck.hpp"

#include <algorithm>
#include <iostream>
#include <random>

Deck::Deck() : rng(std::random_device{}()) {
    deck.reserve(52);
    for (int s = 0; s < 4; ++s) {
        for (int r = static_cast<int>(Card::Rank::Two);
             r <= static_cast<int>(Card::Rank::Ace); ++r) {
            deck.push_back(
                Card(static_cast<Card::Suit>(s), static_cast<Card::Rank>(r)));
        }
    }
}

void Deck::shuffle() { std::shuffle(deck.begin(), deck.end(), rng); }

Card Deck::dealCard() {
    Card c = deck.back();
    deck.pop_back();
    return c;
}

void Deck::burnCard() { deck.pop_back(); }

void Deck::reset() {
    deck.clear();
    deck.reserve(52);
    for (int s = 0; s < 4; ++s) {
        for (int r = static_cast<int>(Card::Rank::Two);
             r <= static_cast<int>(Card::Rank::Ace); ++r) {
            deck.push_back(
                Card(static_cast<Card::Suit>(s), static_cast<Card::Rank>(r)));
        }
    }
}