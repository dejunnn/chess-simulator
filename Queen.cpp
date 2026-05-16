#include "Queen.h"

// Constructor - initialise Queen piece with player and first move status
Queen::Queen(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::QUEEN, player, isFirstMove) {}

// Check if a Queen move is legal
bool Queen::isLegalMove(Position positionFrom, Position positionTo,
                        ChessBoard* chessboard) {
    // Calculate absolute differences in row and column
    int rowDeltaAbs = abs(getRowDelta(positionFrom, positionTo));
    int colDeltaAbs = abs(getColDelta(positionFrom, positionTo));

    // Cannot stay in same position
    if (rowDeltaAbs == 0 && colDeltaAbs == 0) return false;

    // Queen must move in a straight line (horizontal, vertical, or diagonal)
    // Either row or col delta must be 0 (straight line) OR both deltas must be
    // equal (diagonal)
    if ((rowDeltaAbs != colDeltaAbs) && (rowDeltaAbs != 0 && colDeltaAbs != 0))
        return false;

    // Check if path is clear (Queen can't jump over pieces)
    if (!(checkValidPath(positionFrom, positionTo, chessboard))) return false;

    // Cannot capture own piece
    ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);
    if (targetPiece != nullptr &&
        targetPiece->getPlayer() == this->getPlayer()) {
        return false;
    }

    return true;
}
