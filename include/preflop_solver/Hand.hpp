#ifndef HAND_H
#define HAND_H
#include <bitset>
#include <unordered_set>
#include <vector>

#include "Board.hpp"
#include "Deck.hpp"
#include "HoleCards.hpp"
#include "Player.hpp"

class Hand {
   public:
    enum class Street { Preflop, Flop, Turn, River, Showdown };
    enum class ActionType { Fold, Call, Bet, Raise, Check, BlindSB, BlindBB };

   private:
    int handId;
    Deck deck;
    Board board;
    int potSize;
    int smallBlind;
    int bigBlind;
    int currentIndex;
    int buttonIndex;
    Street currentStreet;
    int currentBet;

    struct PlayerHandState {
        Player* player;
        HoleCards holeCards;
        bool inHand;
        bool allIn;
        bool hasActedThisStreet;
        int chipsCommitted;
        int chipsCommittedCurrentStreet;
    };

    std::vector<PlayerHandState> players;

    struct Action {
        Street street;
        Player* player;
        ActionType type;
        int amount;
    };
    std::vector<Action> actions;

   public:
    Hand(const std::vector<Player*>& li, int handId, int smallBlind,
         int bigBlind);
    void postBlinds();
    void takeAction(ActionType type, int amount);
    int getPotSize() const { return potSize; };
    void advanceStreet();
    void advancePlayer();
    bool isBettingRoundComplete() const;
    // std::bitset<52> getBinary(HoleCards& hc) const;
    std::bitset<52> getBoardBitset() const;
    std::string getBoard() const;
};

#endif