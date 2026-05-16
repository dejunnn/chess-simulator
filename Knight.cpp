#include "Knight.h"

// Constructor - initialise Knight piece with player and first move status
Knight::Knight(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::KNIGHT, player, isFirstMove) {}

// Check if a Knight move is legal
bool Knight::isLegalMove(Position positionFrom, Position positionTo,
                         ChessBoard* chessboard) {
    // Calculate absolute differences in row and column
    int rowDeltaAbs = abs(getRowDelta(positionFrom, positionTo));
    int colDeltaAbs = abs(getColDelta(positionFrom, positionTo));

    // Knight must move in an "L" shape in any direction: (2,1) or (1,2)
    if (!((rowDeltaAbs == 1 && colDeltaAbs == 2) ||
          (rowDeltaAbs == 2 && colDeltaAbs == 1)))
        return false;

    // Cannot capture own piece
    // NOTE: Knight can jump over other pieces, so no path check needed
    ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);
    if (targetPiece != nullptr &&
        targetPiece->getPlayer() == this->getPlayer()) {
        return false;
    }

    return true;
}
