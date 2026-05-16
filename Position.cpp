#include "Position.h"

#include <iostream>

// Default constructor - initialise to (0,0)
Position::Position() : row(0), col(0) {}

// Constructor from row and column coordinates
Position::Position(int row, int col) : row(row), col(col) {}

// Constructor from file (character) and rank (character)
Position::Position(char file, char rank) {
    col = file - 'A';  // Convert file 'A'-'H' to column 0-7
    row = '8' - rank;  // Convert rank '8'-'1' to row 0-7
    if (!isValid()) row = col = -1;
}

// Constructor from algebraic notation string
Position::Position(const std::string& notation) {
    if (notation.length() == 2) {
        col = notation[0] - 'A';  // First char is file
        row = '8' - notation[1];  // Second char is rank
        if (!isValid()) row = col = -1;
    } else {
        // Invalid notation - set to invalid position
        row = col = -1;
    }
}

// Convert position to algebraic notation
std::string Position::toNotation() const {
    std::string result;
    result += char('A' + col);  // Column to file character
    result += char('8' - row);  // Row to rank character
    return result;
}

// Get the file character ('A' to 'H')
char Position::getFile() const { return char('A' + col); }

// Get the rank character ('1' to '8')
char Position::getRank() const { return char('8' - row); }

// Check if position is within valid board boundaries
bool Position::isValid() const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

// Equality operator - positions are equal if both row and col match
bool Position::operator==(const Position& other) const {
    return row == other.row && col == other.col;
}

// Inequality operator - positions are non equal if row and col dont match
bool Position::operator!=(const Position& other) const {
    return !(*this == other);
}

// Stream output operator - outputs position in algebraic notation
std::ostream& operator<<(std::ostream& os, const Position& position) {
    return os << position.toNotation();
}
