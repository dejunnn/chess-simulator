#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include "ChessPiece.h"
#include "MoveStatus.h"
#include "Player.h"

class ChessGame;

/**
 * @class ChessBoard
 * @brief Manages the 8x8 chess board and piece positions.
 *
 * This class maintains the state of the chess board, validates moves,
 * checks for threats, and handles special moves like castling.
 */
class ChessBoard {
  private:
    ChessPiece* board[8][8];  ///< 2D array representing the 8x8 chess board

  public:
    /**
     * @brief Constructs an empty chess board with all positions set to nullptr.
     */
    ChessBoard();

    /**
     * @brief Destructor that cleans up all pieces on the board.
     */
    virtual ~ChessBoard();

    /**
     * @brief Deleted copy constructor to prevent shallow copying.
     */
    ChessBoard(const ChessBoard&) = delete;

    /**
     * @brief Deleted copy assignment operator to prevent shallow copying.
     */
    ChessBoard& operator=(const ChessBoard&) = delete;

    /**
     * @brief Gets the piece at a specific position.
     * @param position The position to query
     * @return Pointer to the ChessPiece at that position, or nullptr if empty
     */
    ChessPiece* getPieceAt(Position position) const;

    /**
     * @brief Sets a piece at a specific position.
     * @param position The position to modify
     * @param chessPiece Pointer to the piece to place (can be nullptr to clear)
     */
    void setPieceAt(Position position, ChessPiece* chessPiece);

    /**
     * @brief Finds the position of a player's King.
     * @param player The player whose King to find
     * @return Position of the King
     */
    Position findKing(Player player) const;

    /**
     * @brief Checks if a position is under attack by the opposing player.
     * @param position The position to check
     * @param player The player who is checking for the threats
     * @return True if the position is threatened by any opposing piece
     */
    bool isPositionThreatened(Position position, Player player);

    /**
     * @brief Checks if a piece has any legal moves from its current position.
     * @param chessPiece The piece to check
     * @param position The current position of the piece
     * @return True if at least one legal move exists
     */
    bool checkLegalMoves(ChessPiece* chessPiece, Position position);

    /**
     * @brief Attempts to execute a move on the board.
     * @param movingPiece The piece being moved
     * @param positionFrom The starting position
     * @param targetPiece The piece at the destination (nullptr if empty)
     * @param positionTo The destination position
     * @param activePlayer The player attempting the move
     * @return MoveStatus indicating the result of the move attempt
     */
    MoveStatus makeMove(ChessPiece* movingPiece, Position positionFrom,
                        ChessPiece* targetPiece, Position positionTo,
                        Player activePlayer);

    /**
     * @brief Attempts to execute a castling move.
     * @param movingKing The King being castled
     * @param positionFrom The King's starting position
     * @param targetPiece The Piece at intended destination (should be nullptr)
     * @param positionTo The King's destination position
     * @param activePlayer The player attempting to castle
     * @return MoveStatus indicating the result of the castling attempt
     */
    MoveStatus castleMove(ChessPiece* movingKing, Position positionFrom,
                          ChessPiece* targetPiece, Position positionTo,
                          Player activePlayer);
};

#endif