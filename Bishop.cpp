#include "Bishop.h"

// Constructor - initialise Bishop piece with player and first move status
Bishop::Bishop(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::BISHOP, player, isFirstMove) {}

// Check if a Bishop move is legal
bool Bishop::isLegalMove(Position positionFrom, Position positionTo,
                         ChessBoard* chessboard) {
    // Calculate absolute differences in row and column
    int rowDeltaAbs = abs(getRowDelta(positionFrom, positionTo));
    int colDeltaAbs = abs(getColDelta(positionFrom, positionTo));

    // Cannot stay in same position
    if (rowDeltaAbs == 0 && colDeltaAbs == 0) return false;

    // Bishop must move diagonally (row and column deltas must be equal)
    if (rowDeltaAbs != colDeltaAbs) return false;

    // Check if path is clear (Bishop can't jump over pieces)
    if (!(checkValidPath(positionFrom, positionTo, chessboard))) return false;

    // Cannot capture own piece
    ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);
    if (targetPiece != nullptr &&
        targetPiece->getPlayer() == this->getPlayer()) {
        return false;
    }

    return true;
}
