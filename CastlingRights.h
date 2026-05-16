#ifndef CASTLINGRIGHTS_H
#define CASTLINGRIGHTS_H

#include <string>

/**
 * @struct CastlingRights
 * @brief Tracks castling availability for both players.
 *
 * This structure maintains castling rights for both kingside and queenside
 * castling for each player. Rights are lost when a king or rook moves, or when
 * castling is performed.
 */
struct CastlingRights {
    bool whiteKingsideRights;   ///< True if White can castle kingside (O-O)
    bool whiteQueensideRights;  ///< True if White can castle queenside (O-O-O)
    bool blackKingsideRights;   ///< True if Black can castle kingside (O-O)
    bool blackQueensideRights;  ///< True if Black can castle queenside (O-O-O)

    /**
     * @brief Constructs CastlingRights from FEN notation.
     * @param fenCastlingData FEN castling availability string
     */
    CastlingRights(const std::string fenCastlingData);
};

#endif