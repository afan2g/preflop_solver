#include <iostream>
#include <map>
#include <vector>
#include <phevaluator/phevaluator.h>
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
    
    std::cout << "board: " << board.toString() << "\n";
    Card c1 = deck.dealCard();
    Card c2 = deck.dealCard();
    Card c3 = deck.dealCard();
    Card c4 = deck.dealCard();
    std::cout << "Hand 1: " << c1.to_string() << " " << c2.to_string() << "\n";
    std::cout << "Hand 1: " << c3.to_string() << " " << c4.to_string() << "\n";
    std::vector<std::string> b = board.toStringList();
    phevaluator::Rank r1 = phevaluator::EvaluateCards(b[0], b[1], b[2], b[3], b[4], c1.to_string(), c2.to_string());
    phevaluator::Rank r2 = phevaluator::EvaluateCards(b[0], b[1], b[2], b[3], b[4], c3.to_string(), c4.to_string());

    std::cout << "Hand 1 rank: " << r1.value() << ", " << r1.describeRank() << ", " << r1.describeCategory() << ", " << r1.describeSampleHand() << "\n";
    std::cout << "Hand 2 rank: " << r2.value() << ", " << r2.describeRank() << ", " << r2.describeCategory() << ", " << r2.describeSampleHand() << "\n";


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