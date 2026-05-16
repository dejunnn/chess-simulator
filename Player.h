#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>

/**
 * @enum Player
 * @brief Represents a chess player (color).
 *
 * This enumeration identifies which player/color is being referenced.
 */
enum class Player { WHITE, BLACK };

/**
 * @brief Toggles between players using the logical NOT operator.
 * @param player The current player
 * @return The opposite player (WHITE becomes BLACK, BLACK becomes WHITE)
 */
Player operator!(Player player);

/**
 * @brief Overloaded stream insertion operator for Player.
 * @param os The output stream to write to
 * @param player The player to output
 * @return Reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const Player player);

#endif