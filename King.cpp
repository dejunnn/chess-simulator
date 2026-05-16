#include "King.h"

#include "ChessPieceType.h"
#include "Rook.h"

// Constructor - initialise King piece with player and first move status
King::King(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::KING, player, isFirstMove) {}

// Check if a King move is legal
// King can move one square in any direction, or castle (2 squares horizontal)
bool King::isLegalMove(Position positionFrom, Position positionTo,
                       ChessBoard* chessboard) {
    // Calculate absolute differences in row and column
    int rowDeltaAbs = abs(getRowDelta(positionFrom, positionTo));
    int colDeltaAbs = abs(getColDelta(positionFrom, positionTo));

    // Normal move: one square in any direction
    if (rowDeltaAbs <= 1 && colDeltaAbs <= 1) {
        // Cannot stay in same position
        if (rowDeltaAbs == 0 && colDeltaAbs == 0) return false;

        // Cannot capture own piece
        ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);
        if (targetPiece != nullptr &&
            targetPiece->getPlayer() == this->getPlayer()) {
            return false;
        }
        return true;
    }

    // Castling: King moves two squares horizontally
    if (rowDeltaAbs == 0 && colDeltaAbs == 2) {
        // King must not have moved and must not be in check
        if (!this->getIsFirstMove() ||
            chessboard->isPositionThreatened(positionFrom, this->getPlayer()))
            return false;

        // Determine castling direction (1 = kingside, -1 = queenside)
        int direction = (positionTo.col > positionFrom.col) ? 1 : -1;
        Position rookPos;
        // Find the rook position based on direction (fixed for castling)
        if (direction == 1) {
            rookPos = Position(positionFrom.row, 7);  // Kingside rook
        } else {
            rookPos = Position(positionFrom.row, 0);  // Queenside rook
        }

        ChessPiece* rook = chessboard->getPieceAt(rookPos);

        // Validate is friendly rook that has not yet moved
        if (rook == nullptr || rook->getType() != ChessPieceType::ROOK ||
            rook->getPlayer() != this->getPlayer() || !rook->getIsFirstMove())
            return false;

        // Check if path between King and Rook is clear
        int col = positionFrom.col + direction;
        while (col != rookPos.col) {
            if (chessboard->getPieceAt(Position(positionFrom.row, col)) !=
                nullptr)
                return false;
            col += direction;
        }

        // Check if King passes through check when performing castling path
        col = positionFrom.col;
        for (int i = 0; i < 2; i++) {
            col += direction;
            if (chessboard->isPositionThreatened(
                    Position(positionFrom.row, col), this->getPlayer()))
                return false;
        }
        return true;
    }

    // Move doesn't match any legal rules for the King
    return false;
}
