#ifndef PLAYER_H
#define PLAYER_H

#include "HoleCards.hpp"

class Player {
   private:
    int id;
    std::string name;
    int bankroll;

   public:
    Player(int id, const std::string& name, int bankroll)
        : id(id), name(name), bankroll(bankroll) {}
    int getId() const { return id; }
    const std::string& getName() const { return name; }
    int getBankroll() const { return bankroll; }
    void setBankroll(int amount) { bankroll = amount; }
    void adjustBankroll(int delta) { bankroll += delta; }
};

#endif