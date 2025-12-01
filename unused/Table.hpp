#ifndef TABLE_H
#define TABLE_H

#include <vector>

#include "Player.hpp"
class Table {
   private:
    int maxSeats;
    int smallBlind;
    int bigBlind;

    std::vector<Player*> seats;
    int buttonSeat;
    int nextHandId;

   public:
    Table(int maxSeats, int smallBlind, int bigBlind);
    void sitPlayer(Player* p, int seat);
    void removePlayer(int seat);

    int getButtonSeat() const;
    void advanceButton();
};

#endif