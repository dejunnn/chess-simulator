#ifndef KING_H
#define KING_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class King
 * @brief Represents the King chess piece.
 *
 * The King can move one square in any direction (horizontally, vertically, or
 * diagonally), and can castle if conditions are met. The King also cannot move
 * into check.
 */
class King : public ChessPiece {
  public:
    /**
     * @brief Constructs a King piece.
     * @param player The player who owns this King
     * @param isFirstMove Whether this King has moved (affects castling rights)
     */
    King(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the King.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is legal, false otherwise
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};

#endif