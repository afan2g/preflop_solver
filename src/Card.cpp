#include "Card.hpp"

#include <string>

std::string Card::to_string() const {
    static const std::string suitStrings[] = {"H", "S", "D", "C"};
    static const std::string rankStrings[] = {"",  "",  "2", "3", "4",
                                              "5", "6", "7", "8", "9",
                                              "T", "J", "Q", "K", "A"};

    return rankStrings[static_cast<int>(rank)] +
           suitStrings[static_cast<int>(suit)];
}
