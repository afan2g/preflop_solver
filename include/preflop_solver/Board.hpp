#ifndef BOARD_H
#define BOARD_H
#include <vector>

#include "Card.hpp"
class Board {
   private:
    std::vector<Card> board;

   public:
    Board() = default;
    enum class BoardState { Preflop, Flop, Turn, River };
    BoardState getBoardState() const;
    const std::vector<Card>& getBoard() const { return board; }
    void addCard(const Card& card);
    std::vector<std::string> toStringList() const;
    std::string toString() const;
};
#endif