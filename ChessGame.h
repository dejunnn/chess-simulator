#ifndef CHESSGAME_H
#define CHESSGAME_H

#include <iostream>
#include <string>
#include <vector>

#include "CastlingRights.h"
#include "ChessBoard.h"
#include "GameStatus.h"
#include "Player.h"

/**
 * @class ChessGame
 * @brief Main game controller for the chess application.
 *
 * This class orchestrates the chess game, managing turns, game state,
 * FEN notation loading, and user move submissions. It uses ChessBoard
 * to manage piece positions and movement validation.
 */
class ChessGame {
  private:
    ChessBoard* chessBoard;  ///< Pointer to the chess board
    Player activePlayer;     ///< The player whose turn it is

    /**
     * @brief Gets the current active player.
     * @return The current active player.
     */
    const Player getActivePlayer() const;

    /**
     * @brief Sets the active player from FEN notation.
     * @param fenActivePlayer FEN active player string ("w" or "b")
     */
    void setActivePlayer(const std::string& fenActivePlayer);

    /**
     * @brief Switches the active player.
     */
    void toggleActivePlayer();

    /**
     * @brief Determines the current game status
     * @return GameStatus enum value representing the current state
     */
    const GameStatus getGameStatus();

    /**
     * @brief Prints the current game status to standard output.
     */
    void printGameStatus();

    /**
     * @brief Checks if the active player is in check.
     * @return True if active player's King is in check, false otherwise
     */
    bool isInCheck();

    /**
     * @brief Checks if the active player has any legal moves.
     * @return True if at least one legal move exists, false otherwise
     */
    bool hasLegalMoves();

    /**
     * @brief Utility function to split a string by a delimiter.
     * @param string The string to split
     * @param delimiter The delimiter character
     * @return Vector of substrings
     */
    std::vector<std::string> splitStringByDelimiter(const std::string& string,
                                                    const char delimiter);

    /**
     * @brief Initialises an empty chess board.
     */
    void initialiseChessBoard();

    /**
     * @brief Loads a chess board state from FEN notation.
     * @param fenPlacementData FEN piece placement string
     * @param fenCastlingData FEN castling rights string
     * @return True if loading was successful, false otherwise
     */
    bool loadChessBoard(const std::string& fenPlacementData,
                        const std::string& fenCastlingData);

    /**
     * @brief Factory method to create a chess piece from FEN notation.
     * @param type Character representing the piece type
     * @param position The position where the piece should be placed
     * @param castlingRights The current castling rights
     * @return Pointer to the newly created ChessPiece
     */
    ChessPiece* createChessPiece(char type, Position position,
                                 CastlingRights castlingRights);

    /**
     * @brief Prints a description of a move result.
     * @param moveStatus The status returned from the move attempt
     * @param movingPiece The piece that was moved (nullptr if empty)
     * @param positionFrom The starting position
     * @param targetPiece The piece at the destination (nullptr if empty)
     * @param positionTo The destination position
     */
    void printMoveStatus(MoveStatus moveStatus, ChessPiece* movingPiece,
                         Position positionFrom, ChessPiece* targetPiece,
                         Position positionTo);

  public:
    /**
     * @brief Constructs a new chess game with an empty board.
     */
    ChessGame();

    /**
     * @brief Destructor that cleans up the chess board.
     */
    virtual ~ChessGame();

    /**
     * @brief Deleted copy constructor to prevent shallow copying.
     */
    ChessGame(const ChessGame&) = delete;

    /**
     * @brief Deleted copy assignment operator to prevent shallow copying.
     */
    ChessGame& operator=(const ChessGame&) = delete;

    /**
     * @brief Loads a complete game state from FEN notation.
     * @param fen The Forsyth-Edwards Notation string describing the board state
     */
    void loadState(const std::string fen);

    /**
     * @brief Submits a move for the active player.
     * @param from Starting position in string notation
     * @param to Destination position in string notation
     */
    void submitMove(const std::string from, const std::string to);
};

#endif