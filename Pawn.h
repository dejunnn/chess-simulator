#ifndef PAWN_H
#define PAWN_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class Pawn
 * @brief Represents the Pawn chess piece.
 *
 * The Pawn moves forward one square (or two on its first move), and captures
 * diagonally. Promotion and en passant is not supported in this program.
 */
class Pawn : public ChessPiece {
  public:
    /**
     * @brief Constructs a Pawn piece.
     * @param player The player who owns this Pawn
     * @param isFirstMove Whether this Pawn has moved
     */
    Pawn(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the Pawn.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is legal, false otherwise
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};
#endif