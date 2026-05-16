#ifndef MOVESTATUS_H
#define MOVESTATUS_H

/**
 * @enum MoveStatus
 * @brief Represents the result status of a chess move attempt.
 *
 * This enumeration defines all possible outcomes when a player attempts
 * to make a move on the chess board.
 */
enum class MoveStatus {
    NOT_PLAYER_TURN,        ///< The piece does not belong to active player
    PLAYER_MOVES,           ///< The piece moved to an empty square
    PLAYER_TAKES,           ///< The piece captured an opposing piece
    POSITION_NOT_OCCUPIED,  ///< The source position is empty
    ILLEGAL_MOVE            ///< The attempted move violates chess rules
};

#endif