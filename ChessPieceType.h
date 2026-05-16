#ifndef CHESSPIECETYPE_H
#define CHESSPIECETYPE_H

#include <iostream>

/**
 * @enum ChessPieceType
 * @brief Represents the type of a chess piece.
 *
 * This enumeration defines all six types of chess pieces used in the game.
 */
enum class ChessPieceType { KING, QUEEN, ROOK, BISHOP, KNIGHT, PAWN };

/**
 * @brief Overloaded stream insertion operator for ChessPieceType.
 * @param os The output stream to write to
 * @param chessPieceType The chess piece type to output
 * @return Reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const ChessPieceType chessPieceType);

#endif