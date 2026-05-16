#ifndef POSITION_H
#define POSITION_H

#include <iostream>
#include <string>

/**
 * @struct Position
 * @brief Represents a position on the chess board.
 *
 * This structure encapsulates a position using both internal (row, col)
 * coordinates and algebraic notation. Rows are 0-7 (rank 1-8),
 * columns are 0-7 (files A-H).
 */
struct Position {
    int row;  ///< Row coordinate (0-7, where 0 is rank 1, 7 is rank 8)
    int col;  ///< Column coordinate (0-7, where 0 is file 'A', 7 is file 'H')

    /**
     * @brief Default constructor creating an invalid position (-1, -1).
     */
    Position();

    /**
     * @brief Constructs a position from row and column coordinates.
     * @param row The row coordinate (0-7)
     * @param col The column coordinate (0-7)
     */
    Position(int row, int col);

    /**
     * @brief Constructs a position from algebraic notation.
     * @param notation Algebraic notation string (A1, E6, etc.)
     */
    Position(const std::string& notation);

    /**
     * @brief Constructs a position from file and rank characters.
     * @param file The file character ('A'-'H')
     * @param rank The rank character ('1'-'8')
     */
    Position(char file, char rank);

    /**
     * @brief Converts the position to algebraic notation.
     * @return String representation in algebraic notation
     */
    std::string toNotation() const;

    /**
     * @brief Gets the file character for this position.
     * @return File character ('A'-'H')
     */
    char getFile() const;

    /**
     * @brief Gets the rank character for this position.
     * @return Rank character ('1'-'8')
     */
    char getRank() const;

    /**
     * @brief Checks if the position is valid.
     * @return True if row and col are both in range, false otherwise
     */
    bool isValid() const;

    /**
     * @brief Equality comparison operator.
     * @param other The position to compare with
     * @return True if both row and col are equal
     */
    bool operator==(const Position& other) const;

    /**
     * @brief Inequality comparison operator.
     * @param other The position to compare with
     * @return True if row or col differs
     */
    bool operator!=(const Position& other) const;
};

/**
 * @brief Overloaded stream insertion operator for Position.
 * @param os The output stream to write to
 * @param position The position to output
 * @return Reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const Position& position);

#endif