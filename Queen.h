#ifndef QUEEN_H
#define QUEEN_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class Queen
 * @brief Represents the Queen chess piece.
 *
 * The Queen combinines the movement of both Rook and Bishop. It can move any
 * number of squares horizontally, vertically, or diagonally.
 */
class Queen : public ChessPiece {
  public:
    /**
     * @brief Constructs a Queen piece.
     * @param player The player who owns this Queen
     * @param isFirstMove Whether this Queen has moved (not used for Queens)
     */
    Queen(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the Queen.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is legal, false otherwise
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};

#endif