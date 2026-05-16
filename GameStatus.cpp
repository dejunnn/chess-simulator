#include "GameStatus.h"

#include <iostream>

// Stream output operator - outputs game status as human-readable string
std::ostream& operator<<(std::ostream& os, const GameStatus gameStatus) {
    switch (gameStatus) {
        case GameStatus::WHITE_IN_CHECK:
            return os << "White is in check";
        case GameStatus::BLACK_IN_CHECK:
            return os << "Black is in check";
        case GameStatus::WHITE_IN_CHECKMATE:
            return os << "White is in checkmate";
        case GameStatus::BLACK_IN_CHECKMATE:
            return os << "Black is in checkmate";
        case GameStatus::WHITE_IN_STALEMATE:
            return os << "White is in stalemate";
        case GameStatus::BLACK_IN_STALEMATE:
            return os << "Black is in stalemate";
        default:
            return os;
    }
}
