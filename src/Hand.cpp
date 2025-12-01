#include "Hand.hpp"

#include <iostream>
#include <string>
#include <unordered_map>

Hand::Hand(const std::vector<Player*>& li, int handId, int smallBlind,
           int bigBlind)
    : handId(handId),
      deck(),
      board(),
      potSize(0),
      smallBlind(smallBlind),
      bigBlind(bigBlind),
      currentIndex(0),
      buttonIndex(li.size() - 3),
      currentStreet(Street::Preflop),
      currentBet(0) {
    deck.shuffle();
    for (Player* p : li) {
        HoleCards hc(deck.dealCard(), deck.dealCard());
        PlayerHandState ps = {p, hc, true, false, false, 0, 0};
        players.push_back(ps);
    }
}
void Hand::postBlinds() {
    auto& sb = players[players.size() - 2];
    auto& bb = players[players.size() - 1];

    Action sbAction = {Street::Preflop, sb.player, ActionType::BlindSB,
                       smallBlind};
    actions.push_back(sbAction);

    Action bbAction = {Street::Preflop, bb.player, ActionType::BlindBB,
                       bigBlind};
    actions.push_back(bbAction);

    sb.chipsCommitted += smallBlind;
    bb.chipsCommitted += bigBlind;
    sb.player->adjustBankroll(-smallBlind);
    bb.player->adjustBankroll(-bigBlind);

    potSize += smallBlind + bigBlind;
    sb.chipsCommittedCurrentStreet += smallBlind;
    bb.chipsCommittedCurrentStreet += bigBlind;
    currentBet = bigBlind;
}

void Hand::takeAction(ActionType type, int amount) {
    PlayerHandState& ps = players[currentIndex];
    if (!ps.inHand || ps.allIn) {
        advancePlayer();
        return;
    }

    switch (type) {
        case ActionType::Fold: {
            ps.inHand = false;
            actions.push_back({currentStreet, ps.player, type, 0});
            break;
        }

        case ActionType::Check: {
            if (ps.chipsCommittedCurrentStreet != currentBet) {
                return;
            }
            actions.push_back({currentStreet, ps.player, type, 0});
            break;
        }

        case ActionType::Call: {
            int toCall = currentBet - ps.chipsCommittedCurrentStreet;
            if (toCall < 0) toCall = 0;

            ps.chipsCommittedCurrentStreet += toCall;
            ps.chipsCommitted += toCall;

            ps.player->adjustBankroll(-toCall);
            potSize += toCall;

            actions.push_back({currentStreet, ps.player, type, toCall});
            break;
        }

        case ActionType::Bet: {
            currentBet = amount;

            ps.chipsCommitted += amount;
            ps.chipsCommittedCurrentStreet += amount;
            ps.player->adjustBankroll(-amount);
            potSize += amount;

            actions.push_back({currentStreet, ps.player, type, amount});
            break;
        }

        case ActionType::Raise: {
            int toCall = currentBet - ps.chipsCommittedCurrentStreet;
            int raiseExtra = amount - currentBet;
            int total = toCall + raiseExtra;

            currentBet = amount;

            ps.chipsCommitted += total;
            ps.chipsCommittedCurrentStreet += total;
            ps.player->adjustBankroll(-total);
            potSize += total;

            actions.push_back({currentStreet, ps.player, type, total});
            break;
        }

        case ActionType::BlindBB:
        case ActionType::BlindSB:
            return;
    }
    ps.hasActedThisStreet = true;
    if (isBettingRoundComplete()) {
        advanceStreet();
    } else {
        advancePlayer();
    }
}

void Hand::advanceStreet() {
    currentBet = 0;
    currentIndex = 0;
    bool firstPlayerFound = false;
    int n = static_cast<int>(players.size());
    int seatIndex = (buttonIndex + 1) % n;
    for (int i = 0; i < n; ++i) {
        PlayerHandState& ps = players[seatIndex];
        ps.hasActedThisStreet = false;
        ps.chipsCommittedCurrentStreet = 0;
        if (!firstPlayerFound && ps.inHand) {
            firstPlayerFound = true;
            currentIndex = seatIndex;
        }
        seatIndex = (seatIndex + 1) % n;
    }
    switch (currentStreet) {
        case Street::Preflop:
            currentStreet = Street::Flop;
            board.addCard(deck.dealCard());
            board.addCard(deck.dealCard());
            board.addCard(deck.dealCard());
            break;
        case Street::Flop:
            currentStreet = Street::Turn;
            board.addCard(deck.dealCard());
            break;
        case Street::Turn:
            currentStreet = Street::River;
            board.addCard(deck.dealCard());
            break;
        case Street::River:
            currentStreet = Street::Showdown;
            break;
        case Street::Showdown:
            break;
    }
}
void Hand::advancePlayer() {
    int n = static_cast<int>(players.size());
    do {
        currentIndex = (currentIndex + 1) % n;
    } while (!players[currentIndex].inHand || players[currentIndex].allIn);
}

bool Hand::isBettingRoundComplete() const {
    bool aggression = (currentBet > 0);
    if (!aggression) {
        for (const auto& ps : players) {
            if (ps.inHand && !ps.allIn && !ps.hasActedThisStreet) {
                return false;
            }
        }
        return true;
    } else {
        for (const auto& ps : players) {
            if (!ps.allIn && ps.inHand &&
                ps.chipsCommittedCurrentStreet != currentBet) {
                return false;
            }
        }

        return true;
    }
}
std::string Hand::getBoard() const {
    std::string res = "";
    for (const auto& c : board.getBoard()) {
        res.append(c.to_string());
    }
    return res;
}

/*
|<--Spades-->|<--Hearts--->|<--Diamond-->|<---Clubs--->|
23456789TJQKA|23456789TJQKA|23456789TJQKA|23456789TJQKA|

*/

std::bitset<52> Hand::getBoardBitset() const {
    std::bitset<52> res(0);
    for (const auto& c : board.getBoard()) {
        int a = static_cast<int>(c.getSuit());
        int b = static_cast<int>(c.getRank()) - 1;
        int pos = 52 - (a * 13 + b);
        res.set(pos);
    }
    return res;
}

std::bitset<52> Hand::get