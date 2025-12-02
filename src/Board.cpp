#include "Board.hpp"

#include <stdexcept>

Board::BoardState Board::getBoardState() const {
    switch (board.size()) {
        case 0:
            return BoardState::Preflop;
        case 3:
            return BoardState::Flop;
        case 4:
            return BoardState::Turn;
        case 5:
            return BoardState::River;
        default:
            throw std::logic_error("invalid number of community cards");
    }
}

void Board::addCard(const Card& card) {
    if (board.size() >= 5) {
        throw std::logic_error("cannot add more than 5 community cards");
    }
    board.push_back(card);
}

std::vector<std::string> Board::toStringList() const {
    std::vector<std::string> res;
    for(const auto& c : board) {
        res.push_back(c.to_string());
    }
    return res;
}

std::string Board::toString() const {
    std::string res;
    for(const auto& c : board) {
        res += c.to_string();
        res += " ";
    }
    if (!res.empty()) {
        res.pop_back(); // remove trailing space
    }
    return res;
}
