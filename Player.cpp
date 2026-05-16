#include "Player.h"

#include <iostream>

// ! operator - toggle player between BLACK and WHITE
Player operator!(Player player) {
    return (player == Player::WHITE) ? Player::BLACK : Player::WHITE;
}

// Stream output operator - outputs player as human-readable string
std::ostream& operator<<(std::ostream& os, const Player player) {
    switch (player) {
        case Player::WHITE:
            os << "White";
            break;
        case Player::BLACK:
            os << "Black";
            break;
    }
    return os;
}
