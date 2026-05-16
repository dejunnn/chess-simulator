#include "Rook.h"

// Constructor - initialise Rook piece with player and first move status
Rook::Rook(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::ROOK, player, isFirstMove) {}

// Check if a Rook move is legal
// Rook can move any distance horizontally or vertically
bool Rook::isLegalMove(Position positionFrom, Position positionTo,
                       ChessBoard* chessboard) {
    // Calculate absolute differences in row and column
    int rowDeltaAbs = abs(getRowDelta(positionFrom, positionTo));
    int colDeltaAbs = abs(getColDelta(positionFrom, positionTo));

    // Cannot stay in same position
    if (rowDeltaAbs == 0 && colDeltaAbs == 0) return false;

    // Rook must move in a straight line (row or column changes, not both)
    if (rowDeltaAbs != 0 && colDeltaAbs != 0) return false;

    // Check if path is clear (Rook can't jump over pieces)
    if (!(checkValidPath(positionFrom, positionTo, chessboard))) return false;

    // Cannot capture own piece
    ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);
    if (targetPiece != nullptr &&
        targetPiece->getPlayer() == this->getPlayer()) {
        return false;
    }

    return true;
}
