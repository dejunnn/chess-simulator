#include "CastlingRights.h"

// Constructor from FEN castling data string
CastlingRights::CastlingRights(const std::string fenCastlingData) {
    // Check if each letter is present in the FEN string
    this->whiteKingsideRights =
        (fenCastlingData.find('K') != std::string::npos);
    this->whiteQueensideRights =
        (fenCastlingData.find('Q') != std::string::npos);
    this->blackKingsideRights =
        (fenCastlingData.find('k') != std::string::npos);
    this->blackQueensideRights =
        (fenCastlingData.find('q') != std::string::npos);
}
