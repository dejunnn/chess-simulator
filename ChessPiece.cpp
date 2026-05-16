#include "ChessPiece.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "ChessGame.h"

// Constructor - initialise piece with type, owner, and first move status
ChessPiece::ChessPiece(ChessPieceType type, Player player, bool isFirstMove)
    : type(type), player(player), isFirstMove(isFirstMove) {}

// Virtual destructor for proper cleanup of derived classes
ChessPiece::~ChessPiece() {}

// Getter for piece type
ChessPieceType ChessPiece::getType() const { return this->type; }

// Getter for player/owner of chess piece
Player ChessPiece::getPlayer() const { return this->player; }

// Getter for first move status
bool ChessPiece::getIsFirstMove() const { return this->isFirstMove; }

// Setter for first move status (updated after piece moves)
void ChessPiece::setIsFirstMove(bool firstMove) {
    this->isFirstMove = firstMove;
}

// Calculate row difference between two positions
const int ChessPiece::getRowDelta(const Position& positionFrom,
                                  const Position& positionTo) const {
    return positionTo.row - positionFrom.row;
}

// Calculate column difference between two positions
const int ChessPiece::getColDelta(const Position& positionFrom,
                                  const Position& positionTo) const {
    return positionTo.col - positionFrom.col;
}

// Convert a delta to a directional increment for traversing a path
const int ChessPiece::getDirectionIncrement(int directionDelta) const {
    if (directionDelta != 0) {
        if (directionDelta > 0)
            return 1;  // Positive delta -> increment by 1
        else
            return -1;  // Negative delta -> decrement by 1
    }
    return 0;  // Zero delta -> no movement in the direction
}

// Check if the path between two positions is clear (no obstructions)
// For pieces able to move multiple squares and can't jump (Rook, Bishop, Queen)
const bool ChessPiece::checkValidPath(const Position& positionFrom,
                                      const Position& positionTo,
                                      ChessBoard* chessboard) const {
    // Calculate direction increments for row and column
    int rowIncrement =
        this->getDirectionIncrement(getRowDelta(positionFrom, positionTo));
    int colIncrement =
        this->getDirectionIncrement(getColDelta(positionFrom, positionTo));

    // Start from the square after the starting position
    int currentRow = positionFrom.row + rowIncrement;
    int currentCol = positionFrom.col + colIncrement;

    // Iterate along the path until we reach the destination
    while (!(currentRow == positionTo.row && currentCol == positionTo.col)) {
        // If there's a piece blocking the path, return false
        if (chessboard->getPieceAt(Position(currentRow, currentCol)))
            return false;
        // Move to next square along the path
        currentRow += rowIncrement;
        currentCol += colIncrement;
    }

    // Path is clear
    return true;
}

// Stream output operator - outputs chess piece based on owner and type
std::ostream& operator<<(std::ostream& os, const ChessPiece& chessPiece) {
    return os << chessPiece.getPlayer() << "'s " << chessPiece.getType();
}