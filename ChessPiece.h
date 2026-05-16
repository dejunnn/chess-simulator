#ifndef CHESSPIECE_H
#define CHESSPIECE_H

#include "ChessPieceType.h"
#include "Player.h"
#include "Position.h"

class ChessBoard;

/**
 * @class ChessPiece
 * @brief Abstract base class representing a chess piece.
 *
 * This class defines the common interface and functionality for all chess
 * pieces. Derived classes (King, Queen, Rook, Bishop, Knight, Pawn) implement
 * specific movement rules through the pure virtual isLegalMove method.
 */
class ChessPiece {
  private:
    ChessPieceType type;  ///< The type of this chess piece
    Player player;        ///< The player who owns this piece
    bool isFirstMove;     ///< Tracks if the piece has moved

  protected:
    /**
     * @brief Calculates the row delta between two positions.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @return The difference in rows (positive or negative)
     */
    const int getRowDelta(const Position& positionFrom,
                          const Position& positionTo) const;

    /**
     * @brief Calculates the column delta between two positions.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @return The difference in columns (positive or negative)
     */
    const int getColDelta(const Position& positionFrom,
                          const Position& positionTo) const;

    /**
     * @brief Converts a delta value to a direction increment (-1, 0, or 1).
     * @param directionDelta The delta value to convert
     * @return -1 for negative delta, 0 for zero delta, 1 for positive delta
     */
    const int getDirectionIncrement(int directionDelta) const;

    /**
     * @brief Checks if the path between two positions is clear of obstructions.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board
     * @return True if the path is clear, false if blocked by any piece
     */
    const bool checkValidPath(const Position& positionFrom,
                              const Position& positionTo,
                              ChessBoard* chessboard) const;

  public:
    /**
     * @brief Constructs a chess piece.
     * @param type The type of the chess piece
     * @param player The player who owns the piece
     * @param isFirstMove Whether this piece has not yet moved
     */
    ChessPiece(ChessPieceType type, Player player, bool isFirstMove);

    /**
     * @brief Virtual destructor for proper cleanup of derived classes.
     */
    virtual ~ChessPiece();

    /**
     * @brief Gets the type of this chess piece.
     * @return The ChessPieceType enum value
     */
    ChessPieceType getType() const;

    /**
     * @brief Gets the player who owns this piece.
     * @return The Player enum value (WHITE or BLACK)
     */
    Player getPlayer() const;

    /**
     * @brief Checks if this is the piece's first move.
     * @return True if the piece has not moved yet
     */
    bool getIsFirstMove() const;

    /**
     * @brief Sets the first move status of the piece.
     * @param isFirstMove The new first move status
     */
    void setIsFirstMove(bool isFirstMove);

    /**
     * @brief Pure virtual function to check if a move is legal for this piece.
     * @param positionFrom The starting position
     * @param positionTo The destination position
     * @param chessboard Pointer to the chess board for context
     * @return True if the move is legal based on the rules, false otherwise
     */
    virtual bool isLegalMove(Position positionFrom, Position positionTo,
                             ChessBoard* chessboard) = 0;
};

/**
 * @brief Overloaded stream insertion operator for ChessPiece.
 * @param os The output stream to write to
 * @param chessPiece The chess piece to output
 * @return Reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const ChessPiece& chessPiece);

#endif