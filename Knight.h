#ifndef KNIGHT_H
#define KNIGHT_H

#include "ChessBoard.h"
#include "ChessPiece.h"
#include "Player.h"
#include "Position.h"

/**
 * @class Knight
 * @brief Represents the Knight chess piece.
 *
 * The Knight moves in an "L" shape: two squares in one direction and one square
 * perpendicular. The Knight is the only piece that can jump over other pieces.
 */
class Knight : public ChessPiece {
  public:
    /**
     * @brief Constructs a Knight piece.
     * @param player The player who owns this Knight
     * @param isFirstMove Whether this Knight has moved (not used for Knights)
     */
    Knight(Player player, bool isFirstMove);

    /**
     * @brief Checks if a move is legal for the Knight.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the move is legal, false otherwise
     */
    bool isLegalMove(Position positionFrom, Position positionTo,
                     ChessBoard* chessboard) override;
};
#endif