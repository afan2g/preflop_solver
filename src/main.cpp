#include <iostream>
#include <map>
#include <vector>

#include "Deck.hpp"
#include "Hand.hpp"
#include "Player.hpp"

int main() {
    Player p1(1, "UTG", 1000);
    Player p2(2, "HJ", 1000);
    Player p3(3, "CO", 1000);
    Player p4(4, "BTN", 1000);
    Player p5(5, "SB", 1000);
    Player p6(6, "BB", 1000);

    std::map<Hand::Street, std::string> sMap = {
        {Hand::Street::Preflop, "Preflop"},
        {Hand::Street::Flop, "Flop"},
        {Hand::Street::Turn, "Turn"},
        {Hand::Street::River, "River"},
        {Hand::Street::Showdown, "Showdown"}};

    std::map<Hand::ActionType, std::string> aMap = {
        {Hand::ActionType::BlindSB, "Post SB"},
        {Hand::ActionType::BlindBB, "Post BB"},
        {Hand::ActionType::Fold, "Fold"},
        {Hand::ActionType::Check, "Check"},
        {Hand::ActionType::Call, "Call"},
        {Hand::ActionType::Bet, "Bet"},
        {Hand::ActionType::Raise, "Raise"},
    };

    std::map<Card::Rank, std::string> rMap = {
        {Card::Rank::Two, "2"},   {Card::Rank::Three, "3"},
        {Card::Rank::Four, "4"},  {Card::Rank::Five, "5"},
        {Card::Rank::Six, "6"},   {Card::Rank::Seven, "7"},
        {Card::Rank::Eight, "8"}, {Card::Rank::Nine, "9"},
        {Card::Rank::Ten, "T"},   {Card::Rank::Jack, "J"},
        {Card::Rank::Queen, "Q"}, {Card::Rank::King, "K"},
        {Card::Rank::Ace, "A"},
    };

    std::map<Card::Suit, std::string> suitMap = {{Card::Suit::Spades, "s"},
                                                 {Card::Suit::Hearts, "h"},
                                                 {Card::Suit::Diamonds, "d"},
                                                 {Card::Suit::Clubs, "c"}};
    // std::vector<Player*> seats = {&p1, &p2, &p3, &p4, &p5, &p6};
    // int handId = 1;
    // int smallBlind = 5;
    // int bigBlind = 10;
    // Hand hand(seats, handId, smallBlind, bigBlind);

    Deck deck;
    Board board;
    deck.reset();
    deck.shuffle();
    board.addCard(deck.dealCard());
    board.addCard(deck.dealCard());
    board.addCard(deck.dealCard());
    board.addCard(deck.dealCard());
    board.addCard(deck.dealCard());
    for (const auto& c : board.getBoard()) {
        std::cout << rMap[c.getRank()] << suitMap[c.getSuit()] << " ";
    }
    std::cout << "\n";

    std::bitset<52> res(0);
    for (const auto& c : board.getBoard()) {
        int a = static_cast<int>(c.getSuit());
        int b = static_cast<int>(c.getRank()) - 1;
        int pos = 52 - (a * 13 + b);
        std::cout << rMap[c.getRank()] << ": " << b << ", ";
        std::cout << suitMap[c.getSuit()] << ": " << a << ", Position: " << pos
                  << "\n";
        res.set(pos);
    }
    std::cout << "|<--Spades-->|<--Hearts--->|<--Diamond-->|<---Clubs--->|"
              << "\n";
    std::cout << "23456789TJQKA|23456789TJQKA|23456789TJQKA|23456789TJQKA|"
              << "\n";

    std::string resString = res.to_string();
    // std::string pString = "";
    for (int i = 0; i < 4; ++i) {
        std::cout << resString.substr(i * 13, 13) << "|";
    }
    std::cout << "\n";

    // std::cout << "Pot after blinds: " << hand.getPotSize() << "\n";

    // using AT = Hand::ActionType;

    // std::cout << "\n--- Preflop ---\n";

    // // UTG folds
    // std::cout << "UTG folds\n";
    // hand.takeAction(AT::Fold, 0);

    // // HJ calls 10
    // std::cout << "HJ calls " << bigBlind << "\n";
    // hand.takeAction(AT::Call, 0);  // amount is ignored for Call in your
    // logic

    // // CO raises to 30
    // std::cout << "CO raises to 30\n";
    // hand.takeAction(AT::Raise, 30);

    // // BTN folds
    // std::cout << "BTN folds\n";
    // hand.takeAction(AT::Fold, 0);

    // // SB calls (20 more)
    // std::cout << "SB calls\n";
    // hand.takeAction(AT::Call, 0);

    // // BB calls (20 more)
    // std::cout << "BB calls\n";
    // hand.takeAction(AT::Call, 0);

    // std::cout << "HJ calls remaining 20\n";
    // hand.takeAction(AT::Call, 0);

    // std::cout << "Pot after preflop: " << hand.getPotSize() << "\n";

    // std::cout << "Flop: " << hand.getBoard() << "\n";

    // std::cout << "\nTest run complete.\n";
    return 0;
}

/*

8s 8d 9s 7d 2d
8: 8, s: 0, Position: 8
8: 8, d: 2, Position: 34
9: 9, s: 0, Position: 9
7: 7, d: 2, Position: 33
2: 2, d: 2, Position: 28
|<--Spades-->|<--Hearts--->|<--Diamond-->|<---Clubs--->|
23456789TJQKA|23456789TJQKA|23456789TJQKA|23456789TJQKA|
0000000000000|0000110000100|0000000000000|0001100000000|



*/