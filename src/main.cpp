#include <iostream>
#include <map>
#include <vector>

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

    std::vector<Player*> seats = {&p1, &p2, &p3, &p4, &p5, &p6};
    int handId = 1;
    int smallBlind = 5;
    int bigBlind = 10;
    Hand hand(seats, handId, smallBlind, bigBlind);

    hand.postBlinds();

    std::cout << "Pot after blinds: " << hand.getPotSize() << "\n";

    using AT = Hand::ActionType;

    std::cout << "\n--- Preflop ---\n";

    // UTG folds
    std::cout << "UTG folds\n";
    hand.takeAction(AT::Fold, 0);

    // HJ calls 10
    std::cout << "HJ calls " << bigBlind << "\n";
    hand.takeAction(AT::Call, 0);  // amount is ignored for Call in your logic

    // CO raises to 30
    std::cout << "CO raises to 30\n";
    hand.takeAction(AT::Raise, 30);

    // BTN folds
    std::cout << "BTN folds\n";
    hand.takeAction(AT::Fold, 0);

    // SB calls (20 more)
    std::cout << "SB calls\n";
    hand.takeAction(AT::Call, 0);

    // BB calls (20 more)
    std::cout << "BB calls\n";
    hand.takeAction(AT::Call, 0);

    std::cout << "HJ calls remaining 20\n";
    hand.takeAction(AT::Call, 0);

    std::cout << "Pot after preflop: " << hand.getPotSize() << "\n";

    std::cout << "Flop: " << hand.getBoard() << "\n";

    std::cout << "\nTest run complete.\n";
    return 0;
}