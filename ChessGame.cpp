#include "ChessGame.h"

#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "Bishop.h"
#include "CastlingRights.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Position.h"
#include "Queen.h"
#include "Rook.h"

// Constructor - initialise game with empty board and White to move
ChessGame::ChessGame() : chessBoard(nullptr), activePlayer(Player::WHITE) {}

// Destructor - cleans up the chess board
ChessGame::~ChessGame() { delete this->chessBoard; }

// Get the active player
const Player ChessGame::getActivePlayer() const { return this->activePlayer; }

// Set the active player from FEN notation string ("w" or "b")
void ChessGame::setActivePlayer(const std::string& fenActivePlayer) {
    if (fenActivePlayer == "w") this->activePlayer = Player::WHITE;
    if (fenActivePlayer == "b") this->activePlayer = Player::BLACK;
}

// Toggle the active player (switch turns)
void ChessGame::toggleActivePlayer() {
    this->activePlayer = !this->activePlayer;
}

// Determine the current game status based on current state
const GameStatus ChessGame::getGameStatus() {
    // Check if the active player is in check
    if (this->isInCheck()) {
        // If in check and no legal moves, it's checkmate
        if (!this->hasLegalMoves())
            return (this->getActivePlayer() == Player::WHITE)
                       ? GameStatus::WHITE_IN_CHECKMATE
                       : GameStatus::BLACK_IN_CHECKMATE;
        // If in check but has legal moves, it's just check
        else
            return (this->getActivePlayer() == Player::WHITE)
                       ? GameStatus::WHITE_IN_CHECK
                       : GameStatus::BLACK_IN_CHECK;
    } else {
        // If not in check but no legal moves, it's stalemate
        if (!this->hasLegalMoves())
            return (this->getActivePlayer() == Player::WHITE)
                       ? GameStatus::WHITE_IN_STALEMATE
                       : GameStatus::BLACK_IN_STALEMATE;
    }
    // Otherwise, game is ongoing
    return GameStatus::ONGOING;
}

// Print the current game status (only for special game states)
void ChessGame::printGameStatus() {
    GameStatus gameStatus = this->getGameStatus();
    if (gameStatus != GameStatus::ONGOING) std::cout << gameStatus << std::endl;
}

// Check if the active player's King is in check
bool ChessGame::isInCheck() {
    Position kingPosition = this->chessBoard->findKing(this->getActivePlayer());
    return this->chessBoard->isPositionThreatened(kingPosition,
                                                  this->getActivePlayer());
}

// Check if the active player has any legal moves
bool ChessGame::hasLegalMoves() {
    // Iterate through all positions on the board
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Position position = Position(row, col);
            ChessPiece* chessPiece = this->chessBoard->getPieceAt(position);

            // Check if this is an active player's piece with legal moves
            if (chessPiece != nullptr &&
                chessPiece->getPlayer() == activePlayer &&
                this->chessBoard->checkLegalMoves(chessPiece, position)) {
                return true;
            }
        }
    }
    // No legal moves found
    return false;
}

// Utility function to split a string by a delimiter
std::vector<std::string> ChessGame::splitStringByDelimiter(
    const std::string& string, const char delimiter) {
    std::vector<std::string> stringVector;
    std::istringstream iss(string);
    std::string substring;
    while (std::getline(iss, substring, delimiter)) {
        stringVector.push_back(substring);
    }
    return stringVector;
}

// Initialise a new empty chess board (deletes old board if exists)
// NOTE: if chessBoard is nullptr, delete is still safe to perform
void ChessGame::initialiseChessBoard() {
    delete this->chessBoard;
    this->chessBoard = new ChessBoard();
}

// Load a chess board from FEN notation
// NOTE: FEN data is always valid for the purposes of this program
bool ChessGame::loadChessBoard(const std::string& fenPlacementData,
                               const std::string& fenCastlingData) {
    // Initialise a fresh board
    this->initialiseChessBoard();

    // Split FEN placement data by '/' to get each rank
    std::vector<std::string> placementFields =
        this->splitStringByDelimiter(fenPlacementData, '/');

    // FEN must have exactly 8 ranks
    if (placementFields.size() != 8) return false;

    // Parse castling rights from FEN
    CastlingRights castlingRights = CastlingRights(fenCastlingData);

    // Iterate through each rank
    for (int row = 0; row < 8; row++) {
        int col = 0;
        // Process each character in the placement data
        for (const char c : placementFields[row]) {
            // Numbers represent empty squares, skip coloumns accordingly
            if (c >= '1' && c <= '8')
                col += (c - '0');
            else {
                // Letters represent pieces, create pieces accordingly
                this->chessBoard->setPieceAt(
                    Position(row, col),
                    this->createChessPiece(c, Position(row, col),
                                           castlingRights));
                col++;
            }
        }
    }
    return true;
}

// Factory method to create a chess piece from FEN data
ChessPiece* ChessGame::createChessPiece(char type, Position position,
                                        CastlingRights castlingRights) {
    // Generate white pieces (uppercase) and black pieces (lowercase) based on
    // information received and processed from the FEN data
    switch (type) {
        case 'K':
            // Check if King is at starting position with castling rights
            if ((castlingRights.whiteKingsideRights ||
                 castlingRights.whiteQueensideRights) &&
                position.toNotation() == "E1")
                return new King(Player::WHITE, true);
            else
                return new King(Player::WHITE, false);
        case 'Q':
            // First move not used for Queen
            return new Queen(Player::WHITE, true);
        case 'R':
            // Check if Rook at starting position with castling rights
            if ((castlingRights.whiteKingsideRights &&
                 position.toNotation() == "H1") ||
                (castlingRights.whiteQueensideRights &&
                 position.toNotation() == "A1"))
                return new Rook(Player::WHITE, true);
            else
                return new Rook(Player::WHITE, false);
        case 'B':
            // First move not used for Bishop
            return new Bishop(Player::WHITE, true);
        case 'N':
            // First move not used for Knight
            return new Knight(Player::WHITE, true);
        case 'P':
            // Check if Pawn on starting rank
            if (position.getRank() == '2')
                return new Pawn(Player::WHITE, true);
            else
                return new Pawn(Player::WHITE, false);
        case 'k':
            // Check if King is at starting position with castling rights
            if ((castlingRights.blackKingsideRights ||
                 castlingRights.blackQueensideRights) &&
                position.toNotation() == "E8")
                return new King(Player::BLACK, true);
            else
                return new King(Player::BLACK, false);
        case 'q':
            // First move not used for Queen
            return new Queen(Player::BLACK, true);
        case 'r':
            // Check if Rook at starting position with castling rights
            if ((castlingRights.blackKingsideRights &&
                 position.toNotation() == "H8") ||
                (castlingRights.blackQueensideRights &&
                 position.toNotation() == "A8"))
                return new Rook(Player::BLACK, true);
            else
                return new Rook(Player::BLACK, false);
        case 'b':
            // First move not used for Bishop
            return new Bishop(Player::BLACK, true);
        case 'n':
            // First move not used for Knight
            return new Knight(Player::BLACK, true);
        case 'p':
            // Check if Pawn on starting rank
            if (position.getRank() == '7')
                return new Pawn(Player::BLACK, true);
            else
                return new Pawn(Player::BLACK, false);
        default:
            return nullptr;
    }
}

// Load a complete game state from FEN (Forsyth-Edwards Notation)
// NOTE: FEN data is always valid for the purposes of this program
void ChessGame::loadState(const std::string fen) {
    // Split FEN into fields: placement, active player, castling
    // NOTE: Only the first 3 fields are processed in this program
    std::vector<std::string> fenFields = this->splitStringByDelimiter(fen, ' ');

    // Load board placement (field 0) and castling rights (field 2)
    this->loadChessBoard(fenFields[0], fenFields[2]);
    // Set active player (field 1)
    this->setActivePlayer(fenFields[1]);

    std::cout << "A new board state is loaded!" << std::endl;

    // Print game status, to notify if loaded position is in a special state
    this->printGameStatus();
}

// Print the result/message of a move attempt
void ChessGame::printMoveStatus(MoveStatus moveStatus, ChessPiece* movingPiece,
                                Position positionFrom, ChessPiece* targetPiece,
                                Position positionTo) {
    switch (moveStatus) {
        case MoveStatus::NOT_PLAYER_TURN:
            std::cout << "It is not " << !(this->getActivePlayer())
                      << "'s turn to move!" << std::endl;
            return;
        case MoveStatus::POSITION_NOT_OCCUPIED:
            std::cout << "There is no piece at position " << positionFrom << "!"
                      << std::endl;
            return;
        case MoveStatus::ILLEGAL_MOVE:
            std::cout << *movingPiece << " cannot move to " << positionTo << "!"
                      << std::endl;
            return;
        case MoveStatus::PLAYER_MOVES:
            std::cout << *movingPiece << " moves from " << positionFrom
                      << " to " << positionTo << std::endl;
            break;
        case MoveStatus::PLAYER_TAKES:
            std::cout << *movingPiece << " moves from " << positionFrom
                      << " to " << positionTo << " taking " << *targetPiece
                      << std::endl;
            break;
    }
}

// Submit a move for the active player
// NOTE: ChessGame is responsible for managing the game, creating and
// deleting chess pieces based on the game state.
void ChessGame::submitMove(const std::string from, const std::string to) {
    // Parse position strings to Position objects
    Position positionFrom = Position(from);
    Position positionTo = Position(to);

    // Validate positions
    if (!positionFrom.isValid() || !positionTo.isValid() || from == to) {
        std::cout << "Position parameters are invalid" << std::endl;
        return;
    }

    // Get pieces at source and destination
    ChessPiece* movingPiece = this->chessBoard->getPieceAt(positionFrom);
    ChessPiece* targetPiece = this->chessBoard->getPieceAt(positionTo);

    // Attempt the move
    MoveStatus moveStatus =
        this->chessBoard->makeMove(movingPiece, positionFrom, targetPiece,
                                   positionTo, this->getActivePlayer());

    // Print the result of the move
    this->printMoveStatus(moveStatus, movingPiece, positionFrom, targetPiece,
                          positionTo);

    // If a piece was captured, delete it
    if (moveStatus == MoveStatus::PLAYER_TAKES) delete targetPiece;

    // If move was successful, toggle player and check game status
    if (moveStatus == MoveStatus::PLAYER_MOVES ||
        moveStatus == MoveStatus::PLAYER_TAKES) {
        this->toggleActivePlayer();
        this->printGameStatus();
    }

    return;
}
