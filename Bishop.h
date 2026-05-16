#ifndef BISHOP_H
#define BISHOP_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class Bishop
 * @brief Represents the Bishop chess piece.
 *
 * The Bishop can move any number of squares diagonally.
 * Each bishop stays on squares of one color throughout the game.
 */
class Bishop : public ChessPiece {
  public:
    /**
     * @brief Constructs a Bishop piece.
     * @param player The player who owns this Bishop
     * @param isFirstMove Whether this Bishop has moved (not used for Bishops)
     */
    Bishop(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the Bishop.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is legal with no obstructions, false otherwise
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};
#endif