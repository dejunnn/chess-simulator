#include "ChessBoard.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "ChessPiece.h"
#include "ChessPieceType.h"
#include "King.h"
#include "Position.h"
#include "Rook.h"

// Constructor - initialise all board positions to nullptr (empty board)
ChessBoard::ChessBoard() : board{{nullptr}} {}

// Destructor - delete all pieces on the board before deleting board
ChessBoard::~ChessBoard() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            delete this->board[i][j];
        }
    }
}

// Get the piece at a specific position (returns nullptr if empty)
ChessPiece* ChessBoard::getPieceAt(Position position) const {
    return this->board[position.row][position.col];
}

// Set a piece at a specific position (use nullptr if empty)
void ChessBoard::setPieceAt(Position position, ChessPiece* chessPiece) {
    this->board[position.row][position.col] = chessPiece;
}

// Execute a castling move and return move status
MoveStatus ChessBoard::castleMove(ChessPiece* movingKing, Position positionFrom,
                                  ChessPiece* targetPiece, Position positionTo,
                                  Player activePlayer) {
    Position rookFrom, rookTo;

    // Determine which side player is castling on (kingside or queenside)
    if (positionTo.col > positionFrom.col) {
        // Kingside castling: Rook moves from h-file to f-file
        rookFrom = Position(positionFrom.row, 7);
        rookTo = Position(positionFrom.row, 5);
    } else {
        // Queenside castling: Rook moves from a-file to d-file
        rookFrom = Position(positionFrom.row, 0);
        rookTo = Position(positionFrom.row, 3);
    }

    // Verify the rook exists and hasn't moved
    ChessPiece* rook = this->getPieceAt(rookFrom);
    if (rook == nullptr || rook->getType() != ChessPieceType::ROOK ||
        !rook->getIsFirstMove())
        return MoveStatus::ILLEGAL_MOVE;

    // Temporarily execute the castling move
    this->setPieceAt(rookTo, rook);
    this->setPieceAt(rookFrom, nullptr);
    this->setPieceAt(positionTo, movingKing);
    this->setPieceAt(positionFrom, nullptr);

    // Check if the King ends up in check (illegal)
    if (isPositionThreatened(positionTo, activePlayer)) {
        // Undo the castling move
        this->setPieceAt(rookTo, nullptr);
        this->setPieceAt(rookFrom, rook);
        this->setPieceAt(positionTo, nullptr);
        this->setPieceAt(positionFrom, movingKing);

        return MoveStatus::ILLEGAL_MOVE;
    }

    return MoveStatus::PLAYER_MOVES;
}

// Execute a move on the board and return move status
// NOTE: ChessBoard is responsible for checking board state and executing (and
// undoing) moves on the board. ChessPiece creation and deletion should be
// managed by ChessGame based on game state.
MoveStatus ChessBoard::makeMove(ChessPiece* movingPiece, Position positionFrom,
                                ChessPiece* targetPiece, Position positionTo,
                                Player activePlayer) {
    // Check if there's a piece at the starting position
    if (movingPiece == nullptr) return MoveStatus::POSITION_NOT_OCCUPIED;

    // Check if the piece belongs to the active player
    if (movingPiece->getPlayer() != activePlayer)
        return MoveStatus::NOT_PLAYER_TURN;

    // Check if the move is legal according to the piece's movement rules
    if (!movingPiece->isLegalMove(positionFrom, positionTo, this))
        return MoveStatus::ILLEGAL_MOVE;

    // Handle special move of Castling
    if (movingPiece->getType() == ChessPieceType::KING &&
        movingPiece->getIsFirstMove() &&
        abs(positionTo.col - positionFrom.col) == 2)
        return castleMove(movingPiece, positionFrom, targetPiece, positionTo,
                          activePlayer);

    // Temporarily execute the move
    this->setPieceAt(positionTo, movingPiece);
    this->setPieceAt(positionFrom, nullptr);

    // Check if this move leaves the player's King in check (illegal)
    if (isPositionThreatened(this->findKing(activePlayer), activePlayer)) {
        // Undo the move
        this->setPieceAt(positionTo, targetPiece);
        this->setPieceAt(positionFrom, movingPiece);
        return MoveStatus::ILLEGAL_MOVE;
    }

    // Move is successful - update first move status
    if (movingPiece->getIsFirstMove()) movingPiece->setIsFirstMove(false);

    // Return appropriate status based on whether a piece was captured
    if (targetPiece == nullptr) return MoveStatus::PLAYER_MOVES;
    return MoveStatus::PLAYER_TAKES;
}

// Find the position of a player's King on the board
Position ChessBoard::findKing(Player player) const {
    // Iterate through all positions
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            ChessPiece* chessPiece = this->board[row][col];
            // Check if this is the King we're looking for
            if (chessPiece != nullptr && chessPiece->getPlayer() == player &&
                chessPiece->getType() == ChessPieceType::KING)
                return Position(row, col);
        }
    }
    // King not found (should not happen if game state is valid)
    return Position(-1, -1);
}

// Check if a position is under attack by the opponent
bool ChessBoard::isPositionThreatened(Position position, Player player) {
    // Iterate through all positions
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            ChessPiece* chessPiece = this->board[row][col];
            // Check if an opponent's piece can legally move to this position
            if (chessPiece != nullptr && chessPiece->getPlayer() == !player &&
                chessPiece->isLegalMove(Position(row, col), position, this))
                return true;
        }
    }
    // Position is safe
    return false;
}

// Check if a piece has any legal moves (used to assess stalemate or checkmate)
bool ChessBoard::checkLegalMoves(ChessPiece* chessPiece, Position position) {
    Player player = chessPiece->getPlayer();

    // Try moving this piece to every position on the board
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Position targetPos(row, col);

            // Skip if this isn't a legal move for the piece
            if (!chessPiece->isLegalMove(position, targetPos, this)) continue;

            // Temporarily execute the move
            ChessPiece* targetPiece = this->getPieceAt(targetPos);
            this->setPieceAt(targetPos, chessPiece);
            this->setPieceAt(position, nullptr);

            // Check if this move leaves the King in check
            bool isKingInCheck =
                isPositionThreatened(this->findKing(player), player);

            // Undo the move
            this->setPieceAt(position, chessPiece);
            this->setPieceAt(targetPos, targetPiece);

            // If this move doesn't result in check, it's a valid option
            if (!isKingInCheck) {
                return true;
            }
        }
    }
    // No legal moves found
    return false;
}
