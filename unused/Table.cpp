#include "../include/preflop_solver/Table.hpp"

Table::Table(int maxSeats, int smallBlind, int bigBlind)
    : maxSeats(maxSeats), smallBlind(smallBlind), bigBlind(bigBlind) {}
void sitPlayer(Player* p, int seat);
void removePlayer(int seat);

int getButtonSeat() const;
void advanceButton();