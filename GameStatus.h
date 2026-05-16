#ifndef GAMESTATUS_H
#define GAMESTATUS_H

#include <iostream>

/**
 * @enum GameStatus
 * @brief Represents the current status of the chess game.
 *
 * This enumeration defines all possible states of the game, including
 * ongoing play, check, checkmate, and stalemate conditions for both players.
 */
enum class GameStatus {
    ONGOING,             ///< The game is in progress with no special conditions
    BLACK_IN_CHECK,      ///< The black king is under attack but can escape
    WHITE_IN_CHECK,      ///< The white king is under attack but can escape
    BLACK_IN_CHECKMATE,  ///< The black king is under attack with no escape
    WHITE_IN_CHECKMATE,  ///< The white king is under attack with no escape
    BLACK_IN_STALEMATE,  ///< Black has no legal moves and not in check (draw)
    WHITE_IN_STALEMATE   ///< White has no legal moves and not in check (draw)
};

/**
 * @brief Overloaded stream insertion operator for GameStatus.
 * @param os The output stream to write to
 * @param gameStatus The game status to output
 * @return Reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const GameStatus gameStatus);

#endif