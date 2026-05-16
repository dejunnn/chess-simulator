#ifndef ROOK_H
#define ROOK_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class Rook
 * @brief Represents the Rook chess piece.
 *
 * The Rook can move any number of squares horizontally or vertically.
 * Special move: castling with the King (when conditions are met).
 */
class Rook : public ChessPiece {
  public:
    /**
     * @brief Constructs a Rook piece.
     * @param player The player who owns this Rook
     * @param isFirstMove Whether this Rook has moved (affects castling rights)
     */
    Rook(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the Rook.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is along a rank or file with no obstructions
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};
#endif