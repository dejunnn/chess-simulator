#include "Pawn.h"

// Constructor - initialise Pawn piece with player and first move status
Pawn::Pawn(Player player, bool isFirstMove)
    : ChessPiece(ChessPieceType::PAWN, player, isFirstMove) {}

// Check if a Pawn move is legal
bool Pawn::isLegalMove(Position positionFrom, Position positionTo,
                       ChessBoard* chessboard) {
    // Calculate row and column deltas
    int rowDelta = getRowDelta(positionFrom, positionTo);
    int colDelta = getColDelta(positionFrom, positionTo);

    // White move up (negative delta), Black move down (positive delta)
    if (this->getPlayer() == Player::WHITE && rowDelta >= 0) return false;
    if (this->getPlayer() == Player::BLACK && rowDelta <= 0) return false;

    // Calculate absolute values
    int rowDeltaAbs = abs(rowDelta);
    int colDeltaAbs = abs(colDelta);

    // Cannot stay in same position
    if (rowDeltaAbs == 0 && colDeltaAbs == 0) return false;

    ChessPiece* targetPiece = chessboard->getPieceAt(positionTo);

    // Check for pawn capture (diagonal move)
    if (colDeltaAbs != 0) {
        // Pawn can only capture one square diagonally forward
        if (!(colDeltaAbs == 1 && rowDeltaAbs == 1)) return false;

        // Must capture an opposing piece
        if (targetPiece != nullptr &&
            targetPiece->getPlayer() != this->getPlayer()) {
            return true;
        }

        // Invalid if not capturing opposing piece
        return false;
    }

    // Check for pawn move (forward move)

    // Destination must be empty as pawn not allowed to capture
    if (targetPiece != nullptr) return false;

    // Move one square forward
    if (rowDeltaAbs == 1) return true;

    // Move two squares forward (only allowed on first move)
    if (rowDeltaAbs == 2 && getIsFirstMove()) {
        // Check if the square being jumped over is also empty
        int direction = (rowDelta > 0) ? 1 : -1;
        Position jumpedPosition(positionFrom.row + direction, positionFrom.col);
        if (chessboard->getPieceAt(jumpedPosition) != nullptr) return false;
        return true;
    }

    // Invalid pawn move
    return false;
}
