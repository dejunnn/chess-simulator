#include "ChessPieceType.h"

#include <iostream>

// Stream output operator - outputs piece type as human-readable string
std::ostream& operator<<(std::ostream& os, const ChessPieceType type) {
    switch (type) {
        case ChessPieceType::KING:
            return os << "King";
        case ChessPieceType::QUEEN:
            return os << "Queen";
        case ChessPieceType::ROOK:
            return os << "Rook";
        case ChessPieceType::BISHOP:
            return os << "Bishop";
        case ChessPieceType::KNIGHT:
            return os << "Knight";
        case ChessPieceType::PAWN:
            return os << "Pawn";
        default:
            return os;
    }
}
